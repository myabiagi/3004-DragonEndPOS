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
  bool addOrder(const std::shared_ptr<Order>& order);

  // save a new online order and its customer balances
  bool addOnlineOrder(const std::shared_ptr<Order>& order);

  // cancel the customer's in-progress or completed online order, refund to account credit, restore points, and take back points
  bool cancelCurrentOnlineOrder(const QString& customerUsername, const QDateTime& cancelledAt);

  // find an order by its unique number
  std::shared_ptr<Order> findByOrderNumber(int orderNumber) const;

  // retrieve a customer's current or historical orders
  std::shared_ptr<Order> getCurrentOrder(const QString& customerUsername) const;
  std::vector<std::shared_ptr<Order>> getOrderHistory(const QString& customerUsername) const;

  // check whether a customer already has a current order
  bool hasCurrentOrder(const QString& customerUsername) const;

  // generate the next unique order number
  int generateOrderNumber();

  // access all stored orders without copying the collection
  const std::vector<std::shared_ptr<Order>>& getAllOrders() const;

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
