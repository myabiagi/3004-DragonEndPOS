#ifndef SQLDATASTORE_H
#define SQLDATASTORE_H

#include "dataStore.h"

#include <QSqlDatabase>
#include <QString>
#include <QVariantList>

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

  bool savePickedUpOrder(const Order& order, const QDateTime& pickedUpAt) override;

  bool saveCancelledOrder(const Order& order,
                          const QDateTime& cancelledAt,
                          int creditRefundedCents,
                          int pointsReversed,
                          int customerLoyaltyPoints,
                          int customerAccountCreditCents) override;

  bool saveCustomerContact(const Customer& customer) override;

  bool saveMenuItemPrice(const MenuItem& item, int priceCents) override;

  // describe the most recent failure
  QString lastError() const;

private:
  // how many rows a statement must change to count as successful
  enum class RowsChanged {
    Any,
    ExactlyOne
  };

  QSqlDatabase database() const;

  // start a transaction, or record why it could not start
  bool begin(QSqlDatabase& db);

  // commit, or roll back and record why the commit failed
  bool commit(QSqlDatabase& db);

  // run one statement with its values; on failure roll back and record why
  bool run(QSqlDatabase& db, const QString& sql, const QVariantList& values,
           RowsChanged rowsChanged, const QString& description);

  // roll back after a failed statement and log the error
  bool fail(QSqlDatabase& db, const QString& message);

  QString connectionName;
  QString errorMessage;
};

#endif
