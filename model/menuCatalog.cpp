#include "menuCatalog.h"

MenuCatalog::MenuCatalog()
  : dataStore(nullptr) {
}

void MenuCatalog::setDataStore(DataStore* store) { dataStore = store; }

bool MenuCatalog::addMenuItem(const std::shared_ptr<MenuItem>& item) {
  if (item == nullptr || findById(item->getId()) != nullptr) {
    return false;
  }

  // store a valid menu item only if its id is not already used
  menuItems.push_back(item);
  return true;
}

std::shared_ptr<MenuItem> MenuCatalog::findById(int id) const {
  for (const std::shared_ptr<MenuItem>& item : menuItems) {
    if (item->getId() == id) {
      return item;
    }
  }

  return nullptr;
}

bool MenuCatalog::updatePrice(int menuItemId, int priceCents) {
  std::shared_ptr<MenuItem> item = findById(menuItemId);

  if (item == nullptr || priceCents <= 0) {
    return false;
  }

  // save the new price before changing the model
  if (dataStore != nullptr && !dataStore->saveMenuItemPrice(*item, priceCents)) {
    return false;
  }

  return item->setPriceCents(priceCents);
}

std::vector<std::shared_ptr<MenuItem>> MenuCatalog::getItemsByCategory(MenuCategory category) const {
  std::vector<std::shared_ptr<MenuItem>> matchingItems;

  for (const std::shared_ptr<MenuItem>& item : menuItems) {
    if (item->getCategory() == category) {
      matchingItems.push_back(item);
    }
  }

  return matchingItems;
}

const std::vector<std::shared_ptr<MenuItem>>& MenuCatalog::getAllItems() const {
  return menuItems;
}
