#include "cashierController.h"

CashierController::CashierController(PickupQueue& pickupQueue)
  : pickupQueue(pickupQueue) {
}

std::vector<std::shared_ptr<Order>> CashierController::getPickupOrders() const {
  return pickupQueue.getOrders();
}

std::shared_ptr<Order> CashierController::getOrderDetails(int orderNumber) const {
  return pickupQueue.findByOrderNumber(orderNumber);
}

CashierActionResult CashierController::markPickedUp(int orderNumber) {
  CashierActionResult result;

  // the model saves the pickup and removes the order from the queue
  switch (pickupQueue.markPickedUp(orderNumber)) {
    case PickupStatus::PickedUp:
      result.success = true;
      result.message = QStringLiteral("Order #%1 was picked up.").arg(orderNumber);
      break;

    case PickupStatus::NotFound:
      result.message = "The order is not waiting for pickup.";
      break;

    case PickupStatus::Failed:
      result.message = "The order could not be marked as picked up. Please try again.";
      break;
  }

  return result;
}
