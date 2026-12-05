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

// completed orders retrieved from the repository, oldest first for display
class PickupQueue {
public:
  explicit PickupQueue(OrderRepository& repository);

  // access the first completed order waiting for pickup
  std::shared_ptr<Order> front() const;

  // find an order waiting for pickup
  std::shared_ptr<Order> findByOrderNumber(int orderNumber) const;

  // retrieve all waiting orders, oldest first
  std::vector<std::shared_ptr<Order>> getOrders() const;

  // access queue information
  bool isEmpty() const;
  std::size_t size() const;

  // hand any waiting order to its customer, since customers collect their orders in any order
  PickupStatus markPickedUp(int orderNumber, const QDateTime& pickedUpAt);

private:
  OrderRepository& repository;
};

#endif
