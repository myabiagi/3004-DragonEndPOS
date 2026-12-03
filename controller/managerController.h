#ifndef MANAGERCONTROLLER_H
#define MANAGERCONTROLLER_H

#include "menuCatalog.h"

#include <memory>
#include <vector>

class ManagerController {
public:
  // use the application's existing menu catalogue
  explicit ManagerController(MenuCatalog& menuCatalog);

  const std::vector<std::shared_ptr<MenuItem>>& getMenuItems() const;

  std::vector<std::shared_ptr<MenuItem>> getMenuItemsByCategory(MenuCategory category) const;

  std::shared_ptr<MenuItem> getMenuItemDetails(int menuItemId) const;

private:
  MenuCatalog& menuCatalog;
};

#endif
