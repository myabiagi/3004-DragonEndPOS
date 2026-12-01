#ifndef SQLDATASTORE_H
#define SQLDATASTORE_H

#include "dataStore.h"

#include <QSqlDatabase>
#include <QString>

// saves model changes to the sqlite database. each save runs in one
// transaction, so it either happens completely or not at all
class SqlDataStore : public DataStore {
public:
  // use the qt sql connection opened by DatabaseManager
  explicit SqlDataStore(const QString& connectionName);

  bool saveNewOrder(const Order& order,
                    int customerLoyaltyPoints,
                    int customerAccountCreditCents) override;

  bool saveCompletedOrder(const Order& order, int customerLoyaltyPoints) override;

  bool saveCustomerContact(const Customer& customer) override;

  // describe the most recent failure
  QString lastError() const;

private:
  QSqlDatabase database() const;

  // start a transaction, or record why it could not start
  bool begin(QSqlDatabase& db);

  // commit, or roll back and record why the commit failed
  bool commit(QSqlDatabase& db);

  // roll back after a failed statement and log the error
  bool fail(QSqlDatabase& db, const QString& message);

  QString connectionName;
  QString errorMessage;
};

#endif
