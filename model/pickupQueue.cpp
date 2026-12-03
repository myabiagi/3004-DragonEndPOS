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
  if (order == nullptr || order->getStatus() != OrderStatus::Completed) {
    return nullptr;
  }

  return order;
}

std::vector<std::shared_ptr<Order>> PickupQueue::getOrders() const {
  std::vector<std::shared_ptr<Order>> readyOrders;

  // collect orders that are ready for cashier pickup
  for (const std::shared_ptr<Order>& order : repository.getAllOrders()) {
    if (order->getStatus() == OrderStatus::Completed) {
      readyOrders.push_back(order);
    }
  }

  // present the oldest completed order first
  std::sort(readyOrders.begin(), readyOrders.end(),
            [](const std::shared_ptr<Order>& a, const std::shared_ptr<Order>& b) {
              if (a->getPlacedAt() == b->getPlacedAt()) {
                return a->getOrderNumber() < b->getOrderNumber();
              }

              return a->getPlacedAt() < b->getPlacedAt();
            });

  return readyOrders;
}

bool PickupQueue::isEmpty() const { return front() == nullptr; }

std::size_t PickupQueue::size() const { return getOrders().size(); }
