#ifndef PICKUPQUEUE_H
#define PICKUPQUEUE_H

#include "orderRepository.h"

#include <QDateTime>
#include <cstddef>
#include <memory>
#include <vector>

// possible results of a cashier pickup request
enum class PickupStatus {
  PickedUp,
  NotFound,
  Failed
};

// completed orders waiting for the customer to collect them, oldest first. the
// queue is saved in the pickup_queue table and restored from it at startup
class PickupQueue {
public:
  // use the application's order repository for its data store
  explicit PickupQueue(OrderRepository& repository);

  // add a completed order to the back of the queue
  bool enqueue(const std::shared_ptr<Order>& order);

  // take an order out of the queue, for example when it is cancelled
  bool remove(int orderNumber);

  // access the first completed order waiting for pickup
  std::shared_ptr<Order> front() const;

  // find an order waiting for pickup
  std::shared_ptr<Order> findByOrderNumber(int orderNumber) const;

  // retrieve all waiting orders, oldest first
  const std::vector<std::shared_ptr<Order>>& getOrders() const;

  // access queue information
  bool isEmpty() const;
  std::size_t size() const;

  // hand any waiting order to its customer, since customers collect their
  // orders in any order, and record when it was collected
  PickupStatus markPickedUp(int orderNumber, const QDateTime& pickedUpAt);

private:
  OrderRepository& repository;
  std::vector<std::shared_ptr<Order>> orders;
};

#endif
