#ifndef SQLDATASTORE_H
#define SQLDATASTORE_H

#include "dataStore.h"

#include <QSqlDatabase>
#include <QString>
#include <QVariantList>

class DatabaseManager;

class SqlDataStore : public DataStore {
public:
  // use the qt sql connection opened by DatabaseManager
  explicit SqlDataStore(DatabaseManager& databaseManager);

  bool saveNewOrder(const Order& order, int customerLoyaltyPoints, int customerAccountCreditCents) override;

  bool saveCompletedOrder(const Order& order, int customerLoyaltyPoints) override;

  bool savePickedUpOrder(const Order& order, const QDateTime& pickedUpAt) override;

  bool saveCancelledOrder(const Order& order, const QDateTime& cancelledAt, int creditRefundedCents,
                          int pointsReversed, int customerLoyaltyPoints, int customerAccountCreditCents) override;

  bool saveCustomerContact(const Customer& customer, const QString& email, const QString& homeAddress) override;

  bool saveMenuItemPrice(const MenuItem& item, int priceCents) override;

  // describe the most recent failure
  QString lastError() const;

private:
  QSqlDatabase database() const;

  // start a transaction, or record why it could not start
  bool begin(QSqlDatabase& db);

  // commit, or roll back and record why the commit failed
  bool commit(QSqlDatabase& db);

  // run one statement with its values; on failure roll back and record why
  bool run(QSqlDatabase& db, const QString& sql, const QVariantList& values, const QString& description);

  // roll back after a failed statement and log the error
  bool fail(QSqlDatabase& db, const QString& message);

  DatabaseManager& databaseManager;
  QString errorMessage;
};

#endif
