#include "managerController.h"

ManagerController::ManagerController(MenuCatalog& menuCatalog)
  : menuCatalog(menuCatalog) {
}

const std::vector<std::shared_ptr<MenuItem>>& ManagerController::getMenuItems() const {
  return menuCatalog.getAllItems();
}

std::vector<std::shared_ptr<MenuItem>> ManagerController::getMenuItemsByCategory(MenuCategory category) const {
  return menuCatalog.getItemsByCategory(category);
}

std::shared_ptr<MenuItem> ManagerController::getMenuItemDetails(int menuItemId) const {
  return menuCatalog.findById(menuItemId);
}

PriceUpdateResult ManagerController::updateMenuItemPrice(int menuItemId, int priceCents) {
  PriceUpdateResult result;

  if (menuCatalog.findById(menuItemId) == nullptr) {
    result.message = "The menu item was not found.";
    return result;
  }

  // prices are stored as integer cents, so they already have at most two decimal places
  if (priceCents <= 0) {
    result.message = "The price must be greater than zero.";
    return result;
  }

  if (!menuCatalog.updatePrice(menuItemId, priceCents)) {
    result.message = "The price could not be updated.";
    return result;
  }

  result.success = true;
  result.message = "The price was updated successfully.";
  return result;
}
