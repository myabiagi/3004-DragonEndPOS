#include "pickupQueue.h"

#include <algorithm>

PickupQueue::PickupQueue(OrderRepository& repository)
  : repository(repository) {
}

std::shared_ptr<Order> PickupQueue::front() const {
  std::vector<std::shared_ptr<Order>> orders = getOrders();

  return orders.empty() ? nullptr : orders.front();
}

std::shared_ptr<Order> PickupQueue::findByOrderNumber(int orderNumber) const {
  std::shared_ptr<Order> order = repository.findByOrderNumber(orderNumber);

  // only completed orders belong in the pickup queue
  if (order == nullptr || order->getStatus() != OrderStatus::Completed)
    return nullptr;

  return order;
}

std::vector<std::shared_ptr<Order>> PickupQueue::getOrders() const {
  std::vector<std::shared_ptr<Order>> queuedOrders;

  // collect orders waiting for pickup
  for (const std::shared_ptr<Order>& order : repository.getAllOrders()) {
    if (order->getStatus() == OrderStatus::Completed)
      queuedOrders.push_back(order);
  }

  // display the oldest order first; pickup itself is not fifo
  std::sort(queuedOrders.begin(), queuedOrders.end(),
            [](const std::shared_ptr<Order>& a, const std::shared_ptr<Order>& b) {
              if (a->getPlacedAt() == b->getPlacedAt())
                return a->getOrderNumber() < b->getOrderNumber();

              return a->getPlacedAt() < b->getPlacedAt();
            });

  return queuedOrders;
}

bool PickupQueue::isEmpty() const { return front() == nullptr; }

std::size_t PickupQueue::size() const { return getOrders().size(); }

PickupStatus PickupQueue::markPickedUp(int orderNumber, const QDateTime& pickedUpAt) {
  if (findByOrderNumber(orderNumber) == nullptr)
    return PickupStatus::NotFound;

  if (!repository.markOrderPickedUp(orderNumber, pickedUpAt))
    return PickupStatus::Failed;

  return PickupStatus::PickedUp;
}
