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
  // use the application's pickup queue
  explicit CashierController(PickupQueue& pickupQueue);

  // retrieve completed orders waiting for pickup, oldest first
  std::vector<std::shared_ptr<Order>> getPickupOrders() const;

  // retrieve the details of an order waiting for pickup
  std::shared_ptr<Order> getOrderDetails(int orderNumber) const;

  // hand an order to its customer
  CashierActionResult markPickedUp(int orderNumber);

private:
  PickupQueue& pickupQueue;
};

#endif
