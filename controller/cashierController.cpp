#include "cashierController.h"

CashierController::CashierController(PickupQueue& pickupQueue)
  : pickupQueue(pickupQueue) {
}

std::vector<std::shared_ptr<Order>> CashierController::getReadyOrders() const {
  return pickupQueue.getOrders();
}

std::shared_ptr<Order> CashierController::getOrderDetails(int orderNumber) const {
  return pickupQueue.findByOrderNumber(orderNumber);
}
