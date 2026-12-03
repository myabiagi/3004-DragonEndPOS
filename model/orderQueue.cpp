#include "orderQueue.h"
#include "customer.h"
#include "pickupQueue.h"

#include <algorithm>

OrderQueue::OrderQueue(OrderRepository& repository, PickupQueue& pickupQueue)
  : repository(repository), pickupQueue(pickupQueue) {
}

bool OrderQueue::enqueue(const std::shared_ptr<Order>& order) {
  // only in-progress orders belong in the kitchen queue, each one once
  if (order == nullptr || order->getStatus() != OrderStatus::InProgress ||
      findByOrderNumber(order->getOrderNumber()) != nullptr) {
    return false;
  }

  orders.push_back(order);
  return true;
}

bool OrderQueue::remove(int orderNumber) {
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

std::shared_ptr<Order> OrderQueue::front() const {
  return orders.empty() ? nullptr : orders.front();
}

std::shared_ptr<Order> OrderQueue::findByOrderNumber(int orderNumber) const {
  for (const std::shared_ptr<Order>& order : orders) {
    if (order->getOrderNumber() == orderNumber) {
      return order;
    }
  }

  return nullptr;
}

const std::vector<std::shared_ptr<Order>>& OrderQueue::getOrders() const {
  return orders;
}

bool OrderQueue::isEmpty() const { return orders.empty(); }

std::size_t OrderQueue::size() const { return orders.size(); }

KitchenCompletionStatus OrderQueue::completeFrontOrder(int orderNumber) {
  std::shared_ptr<Order> order = findByOrderNumber(orderNumber);

  if (order == nullptr) {
    return KitchenCompletionStatus::NotFound;
  }

  // only the oldest queued order may be completed
  if (front()->getOrderNumber() != orderNumber) {
    return KitchenCompletionStatus::NotNext;
  }

  std::shared_ptr<Customer> customer = order->getCustomer();

  // the queue holds only in-progress orders, so complete() succeeds once
  // the order is paid; check that before saving anything
  if (customer == nullptr || !order->isPaid() || order->getStatus() != OrderStatus::InProgress) {
    return KitchenCompletionStatus::Failed;
  }

  // save the completion, the credited points and the move to the pickup queue
  // in one step before changing the model
  DataStore* dataStore = repository.getDataStore();
  int pointsAfterCompletion = customer->getLoyaltyPoints() +
                              std::max(0, order->getLoyaltyPointsEarned());

  if (dataStore != nullptr && !dataStore->saveCompletedOrder(*order, pointsAfterCompletion)) {
    return KitchenCompletionStatus::Failed;
  }

  order->complete();

  // earned points are credited only when the order is completed
  customer->addLoyaltyPoints(order->getLoyaltyPointsEarned());

  // the order leaves the kitchen and waits for the cashier
  remove(orderNumber);
  pickupQueue.enqueue(order);

  return KitchenCompletionStatus::Completed;
}
