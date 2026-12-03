#include "sqlDataStore.h"

#include "customer.h"
#include "databaseFormats.h"
#include "menuItem.h"
#include "order.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

namespace {
// customers are matched by username, which is unique regardless of case
const QString customerIdByUsername = QStringLiteral("(SELECT user_id FROM users WHERE username = ?)");
}

SqlDataStore::SqlDataStore(const QString& connectionName)
  : connectionName(connectionName) {
}

bool SqlDataStore::saveNewOrder(const Order& order,
                                int customerLoyaltyPoints,
                                int customerAccountCreditCents) {
  QSqlDatabase db = database();
  const QString what = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db)) {
    return false;
  }

  if (!run(db,
           QStringLiteral("INSERT INTO orders (order_number, customer_user_id, placed_at, "
                          "  subtotal_cents, tax_cents, total_cents, "
                          "  loyalty_points_used, account_credit_used_cents, amount_charged_cents, "
                          "  loyalty_points_earned, is_paid, status, source) "
                          "VALUES (?, %1, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)").arg(customerIdByUsername),
           {order.getOrderNumber(),
            order.getCustomerUsername(),
            DatabaseFormats::timestampToText(order.getPlacedAt()),
            order.getSubtotalCents(),
            order.getTaxCents(),
            order.getTotalCents(),
            order.getLoyaltyPointsUsed(),
            order.getAccountCreditUsedCents(),
            order.getAmountChargedCents(),
            order.getLoyaltyPointsEarned(),
            order.isPaid() ? 1 : 0,
            DatabaseFormats::statusToText(order.getStatus()),
            DatabaseFormats::sourceToText(order.getSource())},
           RowsChanged::ExactlyOne, QStringLiteral("save ") + what)) {
    return false;
  }

  // items keep the price they were sold at
  for (const OrderItem& item : order.getItems()) {
    if (!run(db,
             QStringLiteral("INSERT INTO order_items (order_number, menu_item_id, quantity, unit_price_cents) "
                            "VALUES (?, ?, ?, ?)"),
             {order.getOrderNumber(),
              item.getMenuItem() ? item.getMenuItem()->getId() : 0,
              item.getQuantity(),
              item.getUnitPriceCents()},
             RowsChanged::ExactlyOne, QStringLiteral("save the items of ") + what)) {
      return false;
    }
  }

  if (!run(db,
           QStringLiteral("UPDATE customers SET loyalty_points = ?, account_credit_cents = ? "
                          "WHERE user_id = %1").arg(customerIdByUsername),
           {customerLoyaltyPoints, customerAccountCreditCents, order.getCustomerUsername()},
           RowsChanged::ExactlyOne, QStringLiteral("save the balances for ") + what)) {
    return false;
  }

  // the new order joins the back of the kitchen queue
  if (!run(db, QStringLiteral("INSERT INTO order_queue (order_number) VALUES (?)"),
           {order.getOrderNumber()},
           RowsChanged::ExactlyOne, QStringLiteral("add the kitchen queue entry for ") + what)) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::saveCompletedOrder(const Order& order, int customerLoyaltyPoints) {
  QSqlDatabase db = database();
  const QString what = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db)) {
    return false;
  }

  // only an in-progress order can be completed, matching Order::complete()
  if (!run(db,
           QStringLiteral("UPDATE orders SET status = 'COMPLETED' "
                          "WHERE order_number = ? AND status = 'IN_PROGRESS'"),
           {order.getOrderNumber()},
           RowsChanged::ExactlyOne, QStringLiteral("complete ") + what)) {
    return false;
  }

  if (!run(db,
           QStringLiteral("UPDATE customers SET loyalty_points = ? WHERE user_id = %1")
             .arg(customerIdByUsername),
           {customerLoyaltyPoints, order.getCustomerUsername()},
           RowsChanged::ExactlyOne, QStringLiteral("credit points for ") + what)) {
    return false;
  }

  // the order leaves the kitchen queue and waits for the cashier
  if (!run(db, QStringLiteral("DELETE FROM order_queue WHERE order_number = ?"),
           {order.getOrderNumber()},
           RowsChanged::ExactlyOne, QStringLiteral("remove the kitchen queue entry for ") + what) ||
      !run(db, QStringLiteral("INSERT INTO pickup_queue (order_number) VALUES (?)"),
           {order.getOrderNumber()},
           RowsChanged::ExactlyOne, QStringLiteral("add the pickup queue entry for ") + what)) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::savePickedUpOrder(const Order& order, const QDateTime& pickedUpAt) {
  QSqlDatabase db = database();
  const QString what = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db)) {
    return false;
  }

  // only a completed order can be picked up, matching Order::markPickedUp()
  if (!run(db,
           QStringLiteral("UPDATE orders SET status = 'PICKED_UP', picked_up_at = ? "
                          "WHERE order_number = ? AND status = 'COMPLETED'"),
           {DatabaseFormats::timestampToText(pickedUpAt), order.getOrderNumber()},
           RowsChanged::ExactlyOne, QStringLiteral("mark picked up: ") + what) ||
      !run(db, QStringLiteral("DELETE FROM pickup_queue WHERE order_number = ?"),
           {order.getOrderNumber()},
           RowsChanged::ExactlyOne, QStringLiteral("remove the pickup queue entry for ") + what)) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::saveCancelledOrder(const Order& order,
                                      const QDateTime& cancelledAt,
                                      int creditRefundedCents,
                                      int pointsReversed,
                                      int customerLoyaltyPoints,
                                      int customerAccountCreditCents) {
  QSqlDatabase db = database();
  const QString what = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db)) {
    return false;
  }

  // only a current order can be cancelled, matching Order::cancel()
  if (!run(db,
           QStringLiteral("UPDATE orders SET status = 'CANCELLED', cancelled_at = ?, "
                          "  credit_refunded_cents = ?, points_reversed = ? "
                          "WHERE order_number = ? AND status IN ('IN_PROGRESS', 'COMPLETED')"),
           {DatabaseFormats::timestampToText(cancelledAt), creditRefundedCents, pointsReversed,
            order.getOrderNumber()},
           RowsChanged::ExactlyOne, QStringLiteral("cancel ") + what)) {
    return false;
  }

  if (!run(db,
           QStringLiteral("UPDATE customers SET loyalty_points = ?, account_credit_cents = ? "
                          "WHERE user_id = %1").arg(customerIdByUsername),
           {customerLoyaltyPoints, customerAccountCreditCents, order.getCustomerUsername()},
           RowsChanged::ExactlyOne, QStringLiteral("refund the balances for ") + what)) {
    return false;
  }

  // the order is in at most one queue; remove it from whichever holds it
  if (!run(db, QStringLiteral("DELETE FROM order_queue WHERE order_number = ?"),
           {order.getOrderNumber()},
           RowsChanged::Any, QStringLiteral("remove the kitchen queue entry for ") + what) ||
      !run(db, QStringLiteral("DELETE FROM pickup_queue WHERE order_number = ?"),
           {order.getOrderNumber()},
           RowsChanged::Any, QStringLiteral("remove the pickup queue entry for ") + what)) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::saveCustomerContact(const Customer& customer) {
  QSqlDatabase db = database();

  // a single statement needs no explicit transaction
  QSqlQuery query(db);

  query.prepare(QStringLiteral("UPDATE customers SET email = ?, home_address = ? WHERE user_id = %1")
                  .arg(customerIdByUsername));
  query.addBindValue(customer.getEmail());
  query.addBindValue(customer.getHomeAddress());
  query.addBindValue(customer.getUsername());

  if (!query.exec() || query.numRowsAffected() != 1) {
    errorMessage = QStringLiteral("Could not save contact details for %1: %2")
                     .arg(customer.getUsername(), query.lastError().text());
    qWarning() << errorMessage;
    return false;
  }

  errorMessage.clear();
  return true;
}

bool SqlDataStore::saveMenuItemPrice(const MenuItem& item, int priceCents) {
  QSqlDatabase db = database();

  // a single statement needs no explicit transaction
  QSqlQuery query(db);

  query.prepare(QStringLiteral("UPDATE menu_items SET price_cents = ? WHERE menu_item_id = ?"));
  query.addBindValue(priceCents);
  query.addBindValue(item.getId());

  if (!query.exec() || query.numRowsAffected() != 1) {
    errorMessage = QStringLiteral("Could not save the price of menu item %1: %2")
                     .arg(item.getId()).arg(query.lastError().text());
    qWarning() << errorMessage;
    return false;
  }

  errorMessage.clear();
  return true;
}

QString SqlDataStore::lastError() const { return errorMessage; }

QSqlDatabase SqlDataStore::database() const {
  return QSqlDatabase::database(connectionName, false);
}

bool SqlDataStore::begin(QSqlDatabase& db) {
  if (!db.isOpen() || !db.transaction()) {
    errorMessage = QStringLiteral("Could not start a database transaction: %1").arg(db.lastError().text());
    qWarning() << errorMessage;
    return false;
  }

  errorMessage.clear();
  return true;
}

bool SqlDataStore::commit(QSqlDatabase& db) {
  if (!db.commit()) {
    return fail(db, QStringLiteral("Could not commit to the database: %1").arg(db.lastError().text()));
  }

  return true;
}

bool SqlDataStore::run(QSqlDatabase& db, const QString& sql, const QVariantList& values,
                       RowsChanged rowsChanged, const QString& description) {
  QSqlQuery query(db);
  query.prepare(sql);

  for (const QVariant& value : values) {
    query.addBindValue(value);
  }

  if (!query.exec()) {
    return fail(db, QStringLiteral("Could not %1: %2").arg(description, query.lastError().text()));
  }

  if (rowsChanged == RowsChanged::ExactlyOne && query.numRowsAffected() != 1) {
    return fail(db, QStringLiteral("Could not %1: %2 rows changed instead of 1.")
                      .arg(description)
                      .arg(query.numRowsAffected()));
  }

  return true;
}

bool SqlDataStore::fail(QSqlDatabase& db, const QString& message) {
  db.rollback();
  errorMessage = message;
  qWarning() << errorMessage;
  return false;
}
