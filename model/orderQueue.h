#ifndef ORDERQUEUE_H
#define ORDERQUEUE_H

#include "orderRepository.h"

#include <cstddef>
#include <memory>
#include <vector>

class PickupQueue;

// possible results of a kitchen completion request
enum class KitchenCompletionStatus {
  Completed,
  NotFound,
  NotNext,
  Failed
};

// in-progress orders waiting for the kitchen, first in first out. the queue is
// saved in the order_queue table and restored from it at startup
class OrderQueue {
public:
  // completed orders move from this queue to the pickup queue
  OrderQueue(OrderRepository& repository, PickupQueue& pickupQueue);

  // add an in-progress order to the back of the queue
  bool enqueue(const std::shared_ptr<Order>& order);

  // take an order out of the queue, for example when it is cancelled
  bool remove(int orderNumber);

  // access the first queued order without removing it
  std::shared_ptr<Order> front() const;

  // find an order currently in the kitchen queue
  std::shared_ptr<Order> findByOrderNumber(int orderNumber) const;

  // retrieve all pending orders in fifo order
  const std::vector<std::shared_ptr<Order>>& getOrders() const;

  // access queue information
  bool isEmpty() const;
  std::size_t size() const;

  // complete only the first order, credit its earned loyalty points and move
  // it to the pickup queue
  KitchenCompletionStatus completeFrontOrder(int orderNumber);

private:
  OrderRepository& repository;
  PickupQueue& pickupQueue;
  std::vector<std::shared_ptr<Order>> orders;
};

#endif
