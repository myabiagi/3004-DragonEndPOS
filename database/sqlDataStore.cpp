#include "sqlDataStore.h"

#include "customer.h"
#include "databaseFormats.h"
#include "order.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

namespace {
// customers are matched by username, which is unique regardless of case
const char* customerIdByUsername = "(SELECT user_id FROM users WHERE username = ?)";
}

SqlDataStore::SqlDataStore(const QString& connectionName)
  : connectionName(connectionName) {
}

bool SqlDataStore::saveNewOrder(const Order& order,
                                int customerLoyaltyPoints,
                                int customerAccountCreditCents) {
  QSqlDatabase db = database();

  if (!begin(db)) {
    return false;
  }

  QSqlQuery query(db);

  query.prepare(QStringLiteral(
    "INSERT INTO orders (order_number, customer_user_id, placed_at, "
    "  subtotal_cents, tax_cents, total_cents, "
    "  loyalty_points_used, account_credit_used_cents, amount_charged_cents, "
    "  loyalty_points_earned, is_paid, status, source) "
    "VALUES (?, %1, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)").arg(QLatin1String(customerIdByUsername)));
  query.addBindValue(order.getOrderNumber());
  query.addBindValue(order.getCustomerUsername());
  query.addBindValue(DatabaseFormats::timestampToText(order.getPlacedAt()));
  query.addBindValue(order.getSubtotalCents());
  query.addBindValue(order.getTaxCents());
  query.addBindValue(order.getTotalCents());
  query.addBindValue(order.getLoyaltyPointsUsed());
  query.addBindValue(order.getAccountCreditUsedCents());
  query.addBindValue(order.getAmountChargedCents());
  query.addBindValue(order.getLoyaltyPointsEarned());
  query.addBindValue(order.isPaid() ? 1 : 0);
  query.addBindValue(DatabaseFormats::statusToText(order.getStatus()));
  query.addBindValue(DatabaseFormats::sourceToText(order.getSource()));

  if (!query.exec()) {
    return fail(db, QStringLiteral("Could not save order %1: %2")
                      .arg(order.getOrderNumber())
                      .arg(query.lastError().text()));
  }

  // items keep the price they were sold at
  for (const OrderItem& item : order.getItems()) {
    QSqlQuery itemQuery(db);

    itemQuery.prepare(QStringLiteral(
      "INSERT INTO order_items (order_number, menu_item_id, quantity, unit_price_cents) "
      "VALUES (?, ?, ?, ?)"));
    itemQuery.addBindValue(order.getOrderNumber());
    itemQuery.addBindValue(item.getMenuItem() ? item.getMenuItem()->getId() : 0);
    itemQuery.addBindValue(item.getQuantity());
    itemQuery.addBindValue(item.getUnitPriceCents());

    if (!itemQuery.exec()) {
      return fail(db, QStringLiteral("Could not save the items of order %1: %2")
                        .arg(order.getOrderNumber())
                        .arg(itemQuery.lastError().text()));
    }
  }

  QSqlQuery balances(db);

  balances.prepare(QStringLiteral(
    "UPDATE customers SET loyalty_points = ?, account_credit_cents = ? WHERE user_id = %1")
    .arg(QLatin1String(customerIdByUsername)));
  balances.addBindValue(customerLoyaltyPoints);
  balances.addBindValue(customerAccountCreditCents);
  balances.addBindValue(order.getCustomerUsername());

  if (!balances.exec() || balances.numRowsAffected() != 1) {
    return fail(db, QStringLiteral("Could not save the balances for order %1: %2")
                      .arg(order.getOrderNumber())
                      .arg(balances.lastError().text()));
  }

  return commit(db);
}

bool SqlDataStore::saveCompletedOrder(const Order& order, int customerLoyaltyPoints) {
  QSqlDatabase db = database();

  if (!begin(db)) {
    return false;
  }

  // only an in-progress order can be completed, matching Order::complete()
  QSqlQuery query(db);

  query.prepare(QStringLiteral(
    "UPDATE orders SET status = 'COMPLETED' "
    "WHERE order_number = ? AND status = 'IN_PROGRESS'"));
  query.addBindValue(order.getOrderNumber());

  if (!query.exec() || query.numRowsAffected() != 1) {
    return fail(db, QStringLiteral("Could not complete order %1: %2")
                      .arg(order.getOrderNumber())
                      .arg(query.lastError().text()));
  }

  QSqlQuery points(db);

  points.prepare(QStringLiteral("UPDATE customers SET loyalty_points = ? WHERE user_id = %1")
                   .arg(QLatin1String(customerIdByUsername)));
  points.addBindValue(customerLoyaltyPoints);
  points.addBindValue(order.getCustomerUsername());

  if (!points.exec() || points.numRowsAffected() != 1) {
    return fail(db, QStringLiteral("Could not credit points for order %1: %2")
                      .arg(order.getOrderNumber())
                      .arg(points.lastError().text()));
  }

  return commit(db);
}

bool SqlDataStore::saveCustomerContact(const Customer& customer) {
  QSqlDatabase db = database();
  QSqlQuery query(db);

  // a single statement needs no explicit transaction
  query.prepare(QStringLiteral(
    "UPDATE customers SET email = ?, home_address = ? WHERE user_id = %1")
    .arg(QLatin1String(customerIdByUsername)));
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

bool SqlDataStore::fail(QSqlDatabase& db, const QString& message) {
  db.rollback();
  errorMessage = message;
  qWarning() << errorMessage;
  return false;
}
