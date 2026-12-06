#include "orderController.h"

#include "dateFormat.h"

OrderController::OrderController(SessionController& sessionController, MenuCatalog& menuCatalog, OrderRepository& orderRepository, PricingService& pricingService)
  : sessionController(sessionController),
    menuCatalog(menuCatalog),
    orderRepository(orderRepository),
    pricingService(pricingService) {
}

std::shared_ptr<Order> OrderController::getCurrentOrder() const {
  std::shared_ptr<Customer> customer = sessionController.getCurrentCustomer();

  if (customer == nullptr)
    return nullptr;

  return orderRepository.getCurrentOrder(customer->getUsername());
}

std::vector<std::shared_ptr<Order>> OrderController::getOrderHistory() const {
  std::shared_ptr<Customer> customer = sessionController.getCurrentCustomer();

  if (customer == nullptr) {
    return {};
  }

  return orderRepository.getOrderHistory(customer->getUsername());
}

PriceBreakdown OrderController::previewOnlineOrder(const std::vector<std::pair<int, int>>& cartLines,
                                                   int requestedLoyaltyPoints,
                                                   int requestedAccountCreditCents) const {
  std::shared_ptr<Customer> customer = sessionController.getCurrentCustomer();

  if (customer == nullptr)
    return PriceBreakdown();

  std::vector<OrderItem> items = buildOrderItems(cartLines);

  return pricingService.calculate(items, requestedLoyaltyPoints, requestedAccountCreditCents,
                                  customer->getLoyaltyPoints(), customer->getAccountCreditCents());
}

OrderPlacementResult OrderController::placeOnlineOrder(const std::vector<std::pair<int, int>>& cartLines,
                                                       int requestedLoyaltyPoints,
                                                       int requestedAccountCreditCents) {
  OrderPlacementResult result;
  std::shared_ptr<Customer> customer = sessionController.getCurrentCustomer();

  if (customer == nullptr) {
    result.message = "A customer must be logged in.";
    return result;
  }

  // report the one-current-order rule enforced by the repository
  if (orderRepository.hasCurrentOrder(customer->getUsername())) {
    result.message = "Only one order can be placed at a time";
    return result;
  }

  std::vector<OrderItem> items = buildOrderItems(cartLines);

  if (items.empty()) {
    result.message = "The order must contain at least one item.";
    return result;
  }

  if (!Order::areItemsValid(items)) {
    result.message = "The order contains an invalid item or quantity.";
    return result;
  }

  PriceBreakdown price = pricingService.calculate(items, requestedLoyaltyPoints, requestedAccountCreditCents,
                                                  customer->getLoyaltyPoints(), customer->getAccountCreditCents());

  if (!price.valid) {
    result.message = "The order could not be calculated.";
    return result;
  }

  // create the order from the values calculated by the model
  std::shared_ptr<Order> order = std::make_shared<Order>(
    orderRepository.generateOrderNumber(),
    customer,
    DateFormat::currentMinute(),
    items,
    price.subtotalCents,
    price.taxCents,
    price.totalCents,
    price.loyaltyPointsUsed,
    price.accountCreditUsedCents,
    price.amountChargedCents,
    price.loyaltyPointsEarned,
    OrderStatus::InProgress,
    OrderSource::Online
  );

  // the repository handles balance changes and order storage
  if (!orderRepository.addOnlineOrder(order)) {
    result.message = "The order could not be placed.";
    return result;
  }

  result.success = true;
  result.message = "The order was placed successfully.";
  result.order = order;

  return result;
}

OrderCancellationResult OrderController::cancelCurrentOnlineOrder() {
  OrderCancellationResult result;
  std::shared_ptr<Customer> customer = sessionController.getCurrentCustomer();

  if (customer == nullptr) {
    result.message = "A customer must be logged in.";
    return result;
  }

  std::shared_ptr<Order> order = orderRepository.getCurrentOrder(customer->getUsername());

  if (order == nullptr) {
    result.message = "There is no current order to cancel.";
    return result;
  }

  if (order->getSource() != OrderSource::Online) {
    result.message = "In-person orders cannot be cancelled.";
    return result;
  }

  if (order->getStatus() != OrderStatus::InProgress &&
      order->getStatus() != OrderStatus::Completed) {
    result.message = "Only In Progress or Completed orders can be cancelled.";
    return result;
  }

  const QDateTime cancelledAt = DateFormat::currentMinute();

  if (!orderRepository.cancelCurrentOnlineOrder(customer->getUsername(), cancelledAt)) {
    result.message = "The order could not be cancelled.";
    return result;
  }

  result.success = true;
  result.message = "The order was cancelled successfully.";
  result.order = order;
  return result;
}

std::vector<OrderItem> OrderController::buildOrderItems(const std::vector<std::pair<int, int>>& cartLines) const {
  std::vector<OrderItem> items;

  for (const std::pair<int, int>& line : cartLines) {
    if (line.second <= 0)
      continue;

    // only build items from real catalogue entries
    std::shared_ptr<MenuItem> menuItem = menuCatalog.findById(line.first);

    if (menuItem != nullptr)
      items.push_back(OrderItem(menuItem, line.second));
  }

  return items;
}
