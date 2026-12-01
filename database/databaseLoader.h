#ifndef DATABASELOADER_H
#define DATABASELOADER_H

#include <QSqlDatabase>
#include <QString>

class MenuCatalog;
class OrderRepository;
class UserDirectory;

class DatabaseLoader {
public:
  // fill empty model collections with the users, menu and orders saved in the
  // database. on failure the collections may be partly filled
  bool load(const QSqlDatabase& db, UserDirectory& users,
            MenuCatalog& menu, OrderRepository& orders);

  // describe the most recent failure
  QString lastError() const;

private:
  bool loadUsers(const QSqlDatabase& db, UserDirectory& users);
  bool loadMenu(const QSqlDatabase& db, MenuCatalog& menu);
  bool loadOrders(const QSqlDatabase& db, UserDirectory& users,
                  MenuCatalog& menu, OrderRepository& orders);

  QString errorMessage;
};

#endif
