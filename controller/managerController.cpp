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
