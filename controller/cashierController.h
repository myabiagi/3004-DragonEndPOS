#ifndef CASHIERCONTROLLER_H
#define CASHIERCONTROLLER_H

#include "pickupQueue.h"

#include <memory>
#include <vector>

class CashierController {
public:
  // use the application's existing pickup queue
  explicit CashierController(PickupQueue& pickupQueue);

  // retrieve completed orders ready for pickup in fifo order
  std::vector<std::shared_ptr<Order>> getReadyOrders() const;

  std::shared_ptr<Order> getOrderDetails(int orderNumber) const;

private:
  PickupQueue& pickupQueue;
};

#endif
