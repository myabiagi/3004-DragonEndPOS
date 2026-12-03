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

class PickupQueue {
public:
  // use the application's existing order repository
  explicit PickupQueue(OrderRepository& repository);

  // access the first completed order waiting for pickup
  std::shared_ptr<Order> front() const;

  // find a completed order waiting for pickup
  std::shared_ptr<Order> findByOrderNumber(int orderNumber) const;

  // retrieve all completed orders in fifo order
  std::vector<std::shared_ptr<Order>> getOrders() const;

  // access queue information
  bool isEmpty() const;
  std::size_t size() const;

  // mark any completed order as picked up
  PickupStatus markPickedUp(int orderNumber, const QDateTime& pickedUpAt);

private:
  OrderRepository& repository;
};

#endif
