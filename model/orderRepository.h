#ifndef ORDERREPOSITORY_H
#define ORDERREPOSITORY_H

#include "dataStore.h"
#include "order.h"

#include <QDateTime>
#include <QString>
#include <memory>
#include <vector>

class OrderQueue;
class PickupQueue;

class OrderRepository {
public:
  OrderRepository();

  // attach the shared data store after loading the saved orders
  void setDataStore(DataStore* store);

  // restore an order without writing it back to the database
  bool restoreOrder(const std::shared_ptr<Order>& order);

  // order lifecycle operations
  bool addOnlineOrder(const std::shared_ptr<Order>& order);
  bool cancelCurrentOnlineOrder(const QString& customerUsername, const QDateTime& cancelledAt);

  // retrieve stored orders
  std::shared_ptr<Order> findByOrderNumber(int orderNumber) const;
  std::shared_ptr<Order> getCurrentOrder(const QString& customerUsername) const;
  std::vector<std::shared_ptr<Order>> getOrderHistory(const QString& customerUsername) const;
  const std::vector<std::shared_ptr<Order>>& getAllOrders() const;

  // check whether a customer already has a current order
  bool hasCurrentOrder(const QString& customerUsername) const;

  // generate the next unique order number
  int generateOrderNumber();

private:
  // only the appropriate queues may request these status transitions
  friend class OrderQueue;
  friend class PickupQueue;

  bool completeOrder(int orderNumber);
  bool markOrderPickedUp(int orderNumber, const QDateTime& pickedUpAt);

  // validate and store orders without duplicating queue membership
  bool canAddOrder(const std::shared_ptr<Order>& order) const;
  void storeOrder(const std::shared_ptr<Order>& order);

  std::vector<std::shared_ptr<Order>> orders;
  int nextOrderNumber;
  DataStore* dataStore;
};

#endif
