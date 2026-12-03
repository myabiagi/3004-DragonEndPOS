#ifndef DATABASELOADER_H
#define DATABASELOADER_H

#include <QSqlDatabase>
#include <QString>

class MenuCatalog;
class OrderQueue;
class OrderRepository;
class PickupQueue;
class UserDirectory;

// builds the domain model from the database at startup: every query record
// becomes the matching object in memory (a users row and its customers or
// staff row become a Customer or Staff subclass, a menu_items row becomes a
// MenuItem, and so on)
class DatabaseLoader {
public:
  // fill empty model collections and queues with the saved data. on failure
  // they may be partly filled
  bool load(const QSqlDatabase& db, UserDirectory& users, MenuCatalog& menu,
            OrderRepository& orders, OrderQueue& kitchenQueue, PickupQueue& pickupQueue);

  // describe the most recent failure
  QString lastError() const;

private:
  bool loadUsers(const QSqlDatabase& db, UserDirectory& users);
  bool loadMenu(const QSqlDatabase& db, MenuCatalog& menu);
  bool loadOrders(const QSqlDatabase& db, UserDirectory& users,
                  MenuCatalog& menu, OrderRepository& orders);
  bool loadQueues(const QSqlDatabase& db, OrderRepository& orders,
                  OrderQueue& kitchenQueue, PickupQueue& pickupQueue);

  QString errorMessage;
};

#endif
