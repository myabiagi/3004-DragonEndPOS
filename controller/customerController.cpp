#include "customerController.h"

#include "dateFormat.h"

CustomerController::CustomerController(SessionController& sessionController,
                                       MenuCatalog& menuCatalog,
                                       OrderRepository& orderRepository)
  : sessionController(sessionController),
    menuCatalog(menuCatalog),
    orderRepository(orderRepository) {
}

bool CustomerController::saveContact(const Customer& customer) {
  // the order repository holds the application's data store, if there is one
  DataStore* dataStore = orderRepository.getDataStore();

  return dataStore == nullptr || dataStore->saveCustomerContact(customer);
}

std::shared_ptr<Customer> CustomerController::getCurrentCustomer() const {
  std::shared_ptr<User> currentUser = sessionController.getCurrentUser();

  if (currentUser == nullptr) {
    return nullptr;
  }

  // check whether the active user is a customer
  return std::dynamic_pointer_cast<Customer>(currentUser);
}

const std::vector<std::shared_ptr<MenuItem>>& CustomerController::getMenuItems() const {
  return menuCatalog.getAllItems();
}

std::vector<std::shared_ptr<MenuItem>> CustomerController::getMenuItemsByCategory(MenuCategory category) const {
  return menuCatalog.getItemsByCategory(category);
}

std::shared_ptr<Order> CustomerController::getCurrentOrder() const {
  std::shared_ptr<Customer> customer = getCurrentCustomer();

  if (customer == nullptr) {
    return nullptr;
  }

  return orderRepository.getCurrentOrder(customer->getUsername());
}

std::vector<std::shared_ptr<Order>> CustomerController::getOrderHistory() const {
  std::shared_ptr<Customer> customer = getCurrentCustomer();

  if (customer == nullptr) {
    return {};
  }

  return orderRepository.getOrderHistory(customer->getUsername());
}

ProfileUpdateResult CustomerController::updateEmail(const QString& email) {
  ProfileUpdateResult result;
  std::shared_ptr<Customer> customer = getCurrentCustomer();

  if (customer == nullptr) {
    result.message = "A customer must be logged in.";
    return result;
  }

  // the customer model validates and updates its own email
  QString previousEmail = customer->getEmail();

  if (!customer->setEmail(email)) {
    result.message = "Email address cannot be empty.";
    return result;
  }

  // keep the old email if the change cannot be saved
  if (!saveContact(*customer)) {
    customer->setEmail(previousEmail);
    result.message = "Email address could not be saved. Please try again.";
    return result;
  }

  result.success = true;
  result.message = "Email address updated.";
  return result;
}

ProfileUpdateResult CustomerController::updateHomeAddress(const QString& homeAddress) {
  ProfileUpdateResult result;
  std::shared_ptr<Customer> customer = getCurrentCustomer();

  if (customer == nullptr) {
    result.message = "A customer must be logged in.";
    return result;
  }

  // the customer model validates and updates its own home address
  QString previousAddress = customer->getHomeAddress();

  if (!customer->setHomeAddress(homeAddress)) {
    result.message = "Home address cannot be empty.";
    return result;
  }

  // keep the old address if the change cannot be saved
  if (!saveContact(*customer)) {
    customer->setHomeAddress(previousAddress);
    result.message = "Home address could not be saved. Please try again.";
    return result;
  }

  result.success = true;
  result.message = "Home address updated.";
  return result;
}

OrderCancellationResult CustomerController::cancelCurrentOrder() {
  OrderCancellationResult result;
  std::shared_ptr<Customer> customer = getCurrentCustomer();

  if (customer == nullptr) {
    result.message = "A customer must be logged in.";
    return result;
  }

  // keep the order so the view can report what was refunded
  std::shared_ptr<Order> order = orderRepository.getCurrentOrder(customer->getUsername());

  // the repository refunds the balances, records the cancellation and
  // removes the order from its queue
  switch (orderRepository.cancelCurrentOrder(customer->getUsername(), DateFormat::currentMinute())) {
    case CancellationStatus::Cancelled:
      result.success = true;
      result.message = QStringLiteral("Order #%1 was cancelled.").arg(order->getOrderNumber());
      result.order = order;
      break;

    case CancellationStatus::NoCurrentOrder:
      result.message = "You have no order that can be cancelled.";
      break;

    case CancellationStatus::Failed:
      result.message = "The order could not be cancelled. Please try again.";
      break;
  }

  return result;
}
