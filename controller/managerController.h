#ifndef MANAGERCONTROLLER_H
#define MANAGERCONTROLLER_H

#include "menuCatalog.h"

#include <QString>
#include <memory>
#include <vector>

// result returned after updating a menu item price
struct PriceUpdateResult {
  bool success = false;
  QString message;
};

class ManagerController {
public:
  // use the application's existing menu catalogue
  explicit ManagerController(MenuCatalog& menuCatalog);

  // retrieve menu items for management
  const std::vector<std::shared_ptr<MenuItem>>& getMenuItems() const;
  std::vector<std::shared_ptr<MenuItem>> getMenuItemsByCategory(MenuCategory category) const;
  std::shared_ptr<MenuItem> getMenuItemDetails(int menuItemId) const;

  // update the price of an existing menu item (cents; must be greater than zero)
  PriceUpdateResult updateMenuItemPrice(int menuItemId, int priceCents);

private:
  MenuCatalog& menuCatalog;
};

#endif
