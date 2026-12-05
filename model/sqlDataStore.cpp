#include "sqlDataStore.h"

#include "customer.h"
#include "databaseFormats.h"
#include "databaseManager.h"
#include "menuItem.h"
#include "order.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

namespace {
// customers are matched by username, which is unique regardless of case
const QString customerIdByUsername = QStringLiteral("(SELECT user_id FROM users WHERE username = ?)");
}

SqlDataStore::SqlDataStore(DatabaseManager& databaseManager)
  : databaseManager(databaseManager) {
}

bool SqlDataStore::saveNewOrder(const Order& order, int customerLoyaltyPoints, int customerAccountCreditCents) {
  QSqlDatabase db = database();
  const QString orderLabel  = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db))
    return false;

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
           QStringLiteral("save ") + orderLabel )) {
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
             QStringLiteral("save the items of ") + orderLabel )) {
      return false;
    }
  }

  if (!run(db,
           QStringLiteral("UPDATE customers SET loyalty_points = ?, account_credit_cents = ? "
                          "WHERE user_id = %1").arg(customerIdByUsername),
           {customerLoyaltyPoints, customerAccountCreditCents, order.getCustomerUsername()},
           QStringLiteral("save the balances for ") + orderLabel )) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::saveCompletedOrder(const Order& order, int customerLoyaltyPoints) {
  QSqlDatabase db = database();
  const QString orderLabel  = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db))
    return false;

  // only an in-progress order can be completed, matching Order::complete()
  if (!run(db,
           QStringLiteral("UPDATE orders SET status = 'COMPLETED' "
                          "WHERE order_number = ? AND status = 'IN_PROGRESS' AND is_paid = 1 "
                          "AND order_number = (SELECT order_number FROM order_queue "
                          "ORDER BY placed_at, order_number LIMIT 1)"),
           {order.getOrderNumber()},
           QStringLiteral("complete ") + orderLabel )) {
    return false;
  }

  if (!run(db,
           QStringLiteral("UPDATE customers SET loyalty_points = ? WHERE user_id = %1")
             .arg(customerIdByUsername),
           {customerLoyaltyPoints, order.getCustomerUsername()},
           QStringLiteral("credit points for ") + orderLabel )) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::savePickedUpOrder(const Order& order, const QDateTime& pickedUpAt) {
  QSqlDatabase db = database();
  const QString orderLabel  = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db))
    return false;

  // only a completed order can be picked up, matching Order::markPickedUp()
  if (!run(db,
           QStringLiteral("UPDATE orders SET status = 'PICKED_UP', picked_up_at = ? "
                          "WHERE order_number = ? AND status = 'COMPLETED' AND is_paid = 1"),
           {DatabaseFormats::timestampToText(pickedUpAt), order.getOrderNumber()},
           QStringLiteral("mark picked up: ") + orderLabel )) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::saveCancelledOrder(const Order& order,  const QDateTime& cancelledAt, int creditRefundedCents,
                                      int pointsReversed, int customerLoyaltyPoints, int customerAccountCreditCents) {
  QSqlDatabase db = database();
  const QString orderLabel  = QStringLiteral("order %1").arg(order.getOrderNumber());

  if (!begin(db))
    return false;

  // only a current order can be cancelled, matching Order::cancel()
  if (!run(db,
           QStringLiteral("UPDATE orders SET status = 'CANCELLED', cancelled_at = ?, "
                          "  credit_refunded_cents = ?, points_reversed = ? "
                          "WHERE order_number = ? AND source = 'ONLINE' AND is_paid = 1 "
                          "AND status IN ('IN_PROGRESS', 'COMPLETED')"),
           {DatabaseFormats::timestampToText(cancelledAt), creditRefundedCents, pointsReversed,
            order.getOrderNumber()},
           QStringLiteral("cancel ") + orderLabel )) {
    return false;
  }

  if (!run(db,
           QStringLiteral("UPDATE customers SET loyalty_points = ?, account_credit_cents = ? "
                          "WHERE user_id = %1").arg(customerIdByUsername),
           {customerLoyaltyPoints, customerAccountCreditCents, order.getCustomerUsername()},
           QStringLiteral("refund the balances for ") + orderLabel )) {
    return false;
  }

  return commit(db);
}

bool SqlDataStore::saveCustomerContact(const Customer& customer, const QString& email, const QString& homeAddress) {
  QSqlDatabase db = database();

  if (!begin(db))
    return false;

  if (!run(db,
           QStringLiteral("UPDATE customers SET email = ?, home_address = ? WHERE user_id = %1")
             .arg(customerIdByUsername),
           {email, homeAddress, customer.getUsername()},
           QStringLiteral("save contact details for %1").arg(customer.getUsername())))
    return false;

  return commit(db);
}

bool SqlDataStore::saveMenuItemPrice(const MenuItem& item, int priceCents) {
  QSqlDatabase db = database();

  if (priceCents <= 0) {
    errorMessage = QStringLiteral("Menu item price must be greater than zero.");
    return false;
  }

  if (!begin(db))
    return false;

  if (!run(db, QStringLiteral("UPDATE menu_items SET price_cents = ? WHERE menu_item_id = ?"),
           {priceCents, item.getId()},
           QStringLiteral("save the price of menu item %1").arg(item.getId())))
    return false;

  return commit(db);
}

QString SqlDataStore::lastError() const { return errorMessage; }

QSqlDatabase SqlDataStore::database() const {
  return databaseManager.database();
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
  if (!db.commit())
    return fail(db, QStringLiteral("Could not commit to the database: %1").arg(db.lastError().text()));

  return true;
}

bool SqlDataStore::run(QSqlDatabase& db, const QString& sql, const QVariantList& values, const QString& description) {
  QSqlQuery query(db);

  if (!query.prepare(sql))
    return fail(db, QStringLiteral("Could not prepare %1: %2").arg(description, query.lastError().text()));

  for (const QVariant& value : values) {
    query.addBindValue(value);
  }

  if (!query.exec())
    return fail(db, QStringLiteral("Could not %1: %2").arg(description, query.lastError().text()));

  if (query.numRowsAffected() != 1) {
    return fail(db, QStringLiteral("Could not %1: %2 rows changed instead of 1.").arg(description).arg(query.numRowsAffected()));
  }

  return true;
}

bool SqlDataStore::fail(QSqlDatabase& db, const QString& message) {
  db.rollback();
  errorMessage = message;
  qWarning() << errorMessage;
  return false;
}
