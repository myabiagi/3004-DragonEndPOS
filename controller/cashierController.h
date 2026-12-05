#ifndef CASHIERCONTROLLER_H
#define CASHIERCONTROLLER_H

#include "pickupQueue.h"

#include <QString>
#include <memory>
#include <vector>

// result returned to the view after a cashier action
struct CashierActionResult {
  bool success = false;
  QString message;
};

class CashierController {
public:
  // use the application's existing pickup queue
  explicit CashierController(PickupQueue& pickupQueue);

  // retrieve completed orders ready for pickup, oldest first for display
  std::vector<std::shared_ptr<Order>> getReadyOrders() const;

  // retrieve the details of any order waiting for pickup
  std::shared_ptr<Order> getOrderDetails(int orderNumber) const;

  // mark a completed order as picked up
  CashierActionResult markOrderPickedUp(int orderNumber);

private:
  PickupQueue& pickupQueue;
};

#endif
