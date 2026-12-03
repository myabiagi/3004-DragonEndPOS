#include "pickupQueue.h"

#include <algorithm>

PickupQueue::PickupQueue(OrderRepository& repository)
  : repository(repository) {
}

bool PickupQueue::enqueue(const std::shared_ptr<Order>& order) {
  // only completed orders wait for pickup, each one once
  if (order == nullptr || order->getStatus() != OrderStatus::Completed ||
      findByOrderNumber(order->getOrderNumber()) != nullptr) {
    return false;
  }

  orders.push_back(order);
  return true;
}

bool PickupQueue::remove(int orderNumber) {
  auto position = std::find_if(orders.begin(), orders.end(),
                               [orderNumber](const std::shared_ptr<Order>& order) {
                                 return order->getOrderNumber() == orderNumber;
                               });

  if (position == orders.end()) {
    return false;
  }

  orders.erase(position);
  return true;
}

std::shared_ptr<Order> PickupQueue::front() const {
  return orders.empty() ? nullptr : orders.front();
}

std::shared_ptr<Order> PickupQueue::findByOrderNumber(int orderNumber) const {
  for (const std::shared_ptr<Order>& order : orders) {
    if (order->getOrderNumber() == orderNumber) {
      return order;
    }
  }

  return nullptr;
}

const std::vector<std::shared_ptr<Order>>& PickupQueue::getOrders() const {
  return orders;
}

bool PickupQueue::isEmpty() const { return orders.empty(); }

std::size_t PickupQueue::size() const { return orders.size(); }

PickupStatus PickupQueue::markPickedUp(int orderNumber, const QDateTime& pickedUpAt) {
  std::shared_ptr<Order> order = findByOrderNumber(orderNumber);

  if (order == nullptr) {
    return PickupStatus::NotFound;
  }

  if (order->getStatus() != OrderStatus::Completed || !order->isPaid() ||
      !pickedUpAt.isValid()) {
    return PickupStatus::Failed;
  }

  // save the pickup before changing the model
  DataStore* dataStore = repository.getDataStore();

  if (dataStore != nullptr && !dataStore->savePickedUpOrder(*order, pickedUpAt)) {
    return PickupStatus::Failed;
  }

  order->markPickedUp(pickedUpAt);
  remove(orderNumber);

  return PickupStatus::PickedUp;
}
