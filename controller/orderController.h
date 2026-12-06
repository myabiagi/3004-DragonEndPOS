#ifndef ORDERCONTROLLER_H
#define ORDERCONTROLLER_H

#include "customer.h"
#include "menuCatalog.h"
#include "orderRepository.h"
#include "pricingService.h"
#include "sessionController.h"

#include <QString>
#include <memory>
#include <utility>
#include <vector>

// result of an online order submission
struct OrderPlacementResult {
  bool success = false;
  QString message;
  std::shared_ptr<Order> order = nullptr;
};

// result of cancelling the customer's current online order
struct OrderCancellationResult {
  bool success = false;
  QString message;
  std::shared_ptr<Order> order = nullptr;
};

class OrderController {
public:
  // use the existing session, menu, order repository and pricing service
  OrderController(SessionController& sessionController, MenuCatalog& menuCatalog, OrderRepository& orderRepository, PricingService& pricingService);

  // retrieve the customer's current and historical orders
  std::shared_ptr<Order> getCurrentOrder() const;
  std::vector<std::shared_ptr<Order>> getOrderHistory() const;

  // calculate checkout values without placing an order
  PriceBreakdown previewOnlineOrder(const std::vector<std::pair<int, int>>& cartLines,
                                    int requestedLoyaltyPoints,
                                    int requestedAccountCreditCents) const;

  // submit an online order for the active customer
  OrderPlacementResult placeOnlineOrder(const std::vector<std::pair<int, int>>& cartLines,
                                        int requestedLoyaltyPoints,
                                        int requestedAccountCreditCents);

  // cancel the active customer's current online order
  OrderCancellationResult cancelCurrentOnlineOrder();

private:
  // convert cart entries into order items using the existing menu
  std::vector<OrderItem> buildOrderItems(const std::vector<std::pair<int, int>>& cartLines) const;

  SessionController& sessionController;
  MenuCatalog& menuCatalog;
  OrderRepository& orderRepository;
  PricingService& pricingService;
};

#endif
