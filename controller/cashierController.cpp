#include "cashierController.h"

#include "dateFormat.h"

CashierController::CashierController(PickupQueue& pickupQueue)
  : pickupQueue(pickupQueue) {
}

std::vector<std::shared_ptr<Order>> CashierController::getReadyOrders() const {
  return pickupQueue.getOrders();
}

std::shared_ptr<Order> CashierController::getOrderDetails(int orderNumber) const {
  return pickupQueue.findByOrderNumber(orderNumber);
}

CashierActionResult CashierController::markOrderPickedUp(int orderNumber) {
  CashierActionResult result;

  PickupStatus status = pickupQueue.markPickedUp(orderNumber, DateFormat::currentMinute());

  switch (status) {
    case PickupStatus::PickedUp:
      result.success = true;
      result.message = "The order was marked as picked up.";
      break;

    case PickupStatus::NotFound:
      result.message = "The order was not found in the pickup queue.";
      break;

    case PickupStatus::Failed:
      result.message = "The order could not be marked as picked up.";
      break;
  }

  return result;
}
