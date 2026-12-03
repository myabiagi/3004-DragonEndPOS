#ifndef MENUCATALOG_H
#define MENUCATALOG_H

#include "dataStore.h"
#include "menuItem.h"

#include <memory>
#include <vector>

class MenuCatalog {
public:
  MenuCatalog();

  // save price changes here before changing the model; without a data store
  // the catalogue works in memory only
  void setDataStore(DataStore* store);

  // add a menu item if its id is unique
  bool addMenuItem(const std::shared_ptr<MenuItem>& item);

  // find a menu item by its unique id
  std::shared_ptr<MenuItem> findById(int id) const;

  // save and update the price of an existing menu item
  bool updatePrice(int menuItemId, int priceCents);

  // retrieve menu items belonging to a category
  std::vector<std::shared_ptr<MenuItem>> getItemsByCategory(MenuCategory category) const;

  // access all menu items without copying the collection
  const std::vector<std::shared_ptr<MenuItem>>& getAllItems() const;

private:
  std::vector<std::shared_ptr<MenuItem>> menuItems;
  DataStore* dataStore;
};

#endif
