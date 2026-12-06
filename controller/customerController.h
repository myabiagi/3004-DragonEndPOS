#ifndef CUSTOMERCONTROLLER_H
#define CUSTOMERCONTROLLER_H

#include "sessionController.h"
#include "customer.h"
#include "menuCatalog.h"

#include <QString>
#include <memory>
#include <vector>

// result returned after updating customer information
struct ProfileUpdateResult {
  bool success = false;
  QString message;
};

class CustomerController {
public:
  // use the existing session and menu
  CustomerController(SessionController& sessionController, MenuCatalog& menuCatalog);

  // retrieve the currently logged-in customer
  std::shared_ptr<Customer> getCurrentCustomer() const;

  // retrieve the cafe menu
  std::vector<std::shared_ptr<MenuItem>> getMenuItemsByCategory(MenuCategory category) const;
  std::shared_ptr<MenuItem> findMenuItem(int menuItemId) const;

  // request updates to the customer's editable information
  ProfileUpdateResult updateEmail(const QString& email);
  ProfileUpdateResult updateHomeAddress(const QString& homeAddress);

private:
  SessionController& sessionController;
  MenuCatalog& menuCatalog;
};

#endif
