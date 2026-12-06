#include "customerController.h"

CustomerController::CustomerController(SessionController& sessionController, MenuCatalog& menuCatalog)
  : sessionController(sessionController), menuCatalog(menuCatalog) {
}

std::shared_ptr<Customer> CustomerController::getCurrentCustomer() const {
  return sessionController.getCurrentCustomer();
}

std::vector<std::shared_ptr<MenuItem>> CustomerController::getMenuItemsByCategory(MenuCategory category) const {
  return menuCatalog.getItemsByCategory(category);
}

std::shared_ptr<MenuItem> CustomerController::findMenuItem(int menuItemId) const {
  return menuCatalog.findById(menuItemId);
}

ProfileUpdateResult CustomerController::updateEmail(const QString& email) {
  ProfileUpdateResult result;
  std::shared_ptr<Customer> customer = getCurrentCustomer();

  if (customer == nullptr) {
    result.message = "A customer must be logged in.";
    return result;
  }

  if (email.trimmed().isEmpty()) {
    result.message = "Email address cannot be empty.";
    return result;
  }

  if (!sessionController.updateCustomerEmail(email)) {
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

  if (homeAddress.trimmed().isEmpty()) {
    result.message = "Home address cannot be empty.";
    return result;
  }

  if (!sessionController.updateCustomerHomeAddress(homeAddress)) {
    result.message = "Home address could not be saved. Please try again.";
    return result;
  }

  result.success = true;
  result.message = "Home address updated.";
  return result;
}
