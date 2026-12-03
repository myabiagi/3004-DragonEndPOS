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

// possible results of a customer cancellation request
enum class CancellationStatus {
  Cancelled,
  NoCurrentOrder,
  Failed
};

class OrderRepository {
public:
  OrderRepository();

  // save changes here before changing the model; without a data store the
  // repository works in memory only
  void setDataStore(DataStore* store);
  DataStore* getDataStore() const;

  // the kitchen and pickup queues that new and cancelled orders join or leave
  void setQueues(OrderQueue* kitchenQueue, PickupQueue* pickupQueue);

  // store an order if its number and customer state are valid
  bool addOrder(const std::shared_ptr<Order>& order);

  // store a new online order, apply its payment balances and add it to the
  // kitchen queue
  bool addOnlineOrder(const std::shared_ptr<Order>& order);

  // cancel the customer's in-progress or completed order: refund the amount
  // charged and the credit used as account credit, restore the points used,
  // take back earned points already credited and remove it from its queue
  CancellationStatus cancelCurrentOrder(const QString& customerUsername,
                                        const QDateTime& cancelledAt);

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
  std::vector<std::shared_ptr<Order>> orders;
  int nextOrderNumber;
  DataStore* dataStore;
  OrderQueue* kitchenQueue;
  PickupQueue* pickupQueue;
};

#endif
