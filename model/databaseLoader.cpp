#include "databaseLoader.h"

#include "administrator.h"
#include "cashier.h"
#include "customer.h"
#include "databaseFormats.h"
#include "ingredient.h"
#include "kitchenStaff.h"
#include "manager.h"
#include "menuCatalog.h"
#include "orderQueue.h"
#include "orderRepository.h"
#include "pickupQueue.h"
#include "userDirectory.h"

#include <QHash>
#include <QSqlError>
#include <QSqlQuery>
#include <map>
#include <memory>
#include <vector>

bool DatabaseLoader::load(const QSqlDatabase& db, UserDirectory& users, MenuCatalog& menu,
                          OrderRepository& orders, OrderQueue& kitchenQueue,
                          PickupQueue& pickupQueue) {
  errorMessage.clear();

  if (!users.getUsers().empty() || !menu.getAllItems().empty() ||
      !orders.getAllOrders().empty() || !kitchenQueue.isEmpty() || !pickupQueue.isEmpty()) {
    errorMessage = QStringLiteral("The model already contains data.");
    return false;
  }

  // users and menu items must exist before the orders that refer to them, and
  // orders before the queues that hold them
  return loadUsers(db, users) && loadMenu(db, menu) &&
         loadOrders(db, users, menu, orders) &&
         loadQueues(db, orders, kitchenQueue, pickupQueue);
}

QString DatabaseLoader::lastError() const { return errorMessage; }

bool DatabaseLoader::loadUsers(const QSqlDatabase& db, UserDirectory& users) {
  QSqlQuery query(db);

  // user_id order matches the order users were first added, which login
  // relies on when two users share a name
  if (!query.exec(QStringLiteral(
        "SELECT u.name, u.username, u.role, "
        "       c.loyalty_number, c.email, c.home_address, "
        "       c.loyalty_points, c.account_credit_cents, s.staff_id "
        "FROM users u "
        "LEFT JOIN customers c ON c.user_id = u.user_id "
        "LEFT JOIN staff s ON s.user_id = u.user_id "
        "ORDER BY u.user_id"))) {
    errorMessage = QStringLiteral("Could not read users: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    QString name = query.value(0).toString();
    QString username = query.value(1).toString();
    UserRole role;

    if (!DatabaseFormats::roleFromText(query.value(2).toString(), role)) {
      errorMessage = QStringLiteral("User %1 has an unknown role.").arg(username);
      return false;
    }

    std::shared_ptr<User> user;

    if (role == UserRole::Customer) {
      if (query.isNull(3)) {
        errorMessage = QStringLiteral("Customer %1 has no customer details.").arg(username);
        return false;
      }

      user = std::make_shared<Customer>(name, username,
                                        query.value(3).toString(),
                                        query.value(4).toString(),
                                        query.value(5).toString(),
                                        query.value(6).toInt(),
                                        query.value(7).toInt());
    } else {
      if (query.isNull(8)) {
        errorMessage = QStringLiteral("Staff member %1 has no staff id.").arg(username);
        return false;
      }

      QString staffId = query.value(8).toString();

      switch (role) {
        case UserRole::KitchenStaff:
          user = std::make_shared<KitchenStaff>(name, username, staffId);
          break;
        case UserRole::Cashier:
          user = std::make_shared<Cashier>(name, username, staffId);
          break;
        case UserRole::Manager:
          user = std::make_shared<Manager>(name, username, staffId);
          break;
        case UserRole::Administrator:
          user = std::make_shared<Administrator>(name, username, staffId);
          break;
        case UserRole::Customer:
          break;
      }
    }

    if (!users.addUser(user)) {
      errorMessage = QStringLiteral("User %1 could not be added.").arg(username);
      return false;
    }
  }

  return true;
}

bool DatabaseLoader::loadMenu(const QSqlDatabase& db, MenuCatalog& menu) {
  QSqlQuery query(db);
  std::map<int, std::shared_ptr<Ingredient>> ingredients;

  if (!query.exec(QStringLiteral("SELECT ingredient_id, name FROM ingredients"))) {
    errorMessage = QStringLiteral("Could not read ingredients: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    int id = query.value(0).toInt();
    ingredients[id] = std::make_shared<Ingredient>(id, query.value(1).toString());
  }

  // std::map keeps menu items in id order, which is the catalog order
  std::map<int, std::shared_ptr<MenuItem>> items;

  if (!query.exec(QStringLiteral("SELECT menu_item_id, name, category, price_cents FROM menu_items"))) {
    errorMessage = QStringLiteral("Could not read menu items: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    int id = query.value(0).toInt();
    MenuCategory category;

    if (!DatabaseFormats::categoryFromText(query.value(2).toString(), category)) {
      errorMessage = QStringLiteral("Menu item %1 has an unknown category.").arg(id);
      return false;
    }

    items[id] = std::make_shared<MenuItem>(id, query.value(1).toString(),
                                           category, query.value(3).toInt());
  }

  // add each recipe in its saved order
  if (!query.exec(QStringLiteral(
        "SELECT menu_item_id, ingredient_id, quantity, unit "
        "FROM menu_item_ingredients ORDER BY menu_item_id, sort_order"))) {
    errorMessage = QStringLiteral("Could not read recipes: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    auto item = items.find(query.value(0).toInt());
    auto ingredient = ingredients.find(query.value(1).toInt());

    // foreign keys make these lookups succeed for a valid database
    if (item == items.end() || ingredient == ingredients.end()) {
      errorMessage = QStringLiteral("A recipe refers to a missing menu item or ingredient.");
      return false;
    }

    item->second->addIngredientRequirement(
      IngredientRequirement(ingredient->second, query.value(2).toDouble(), query.value(3).toString()));
  }

  for (const auto& entry : items) {
    if (!menu.addMenuItem(entry.second)) {
      errorMessage = QStringLiteral("Menu item %1 could not be added.").arg(entry.first);
      return false;
    }
  }

  return true;
}

bool DatabaseLoader::loadOrders(const QSqlDatabase& db, UserDirectory& users,
                                MenuCatalog& menu, OrderRepository& orders) {
  // find customers by username, which is unique regardless of case
  QHash<QString, std::shared_ptr<Customer>> customers;

  for (const std::shared_ptr<User>& user : users.getUsers()) {
    std::shared_ptr<Customer> customer = std::dynamic_pointer_cast<Customer>(user);

    if (customer != nullptr) {
      customers.insert(customer->getUsername().toLower(), customer);
    }
  }

  // collect every order's items in their saved order
  QSqlQuery query(db);
  std::map<int, std::vector<OrderItem>> itemsByOrder;

  if (!query.exec(QStringLiteral(
        "SELECT order_number, menu_item_id, quantity, unit_price_cents "
        "FROM order_items ORDER BY order_number, order_item_id"))) {
    errorMessage = QStringLiteral("Could not read order items: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    std::shared_ptr<MenuItem> menuItem = menu.findById(query.value(1).toInt());

    if (menuItem == nullptr) {
      errorMessage = QStringLiteral("Order %1 refers to a missing menu item.").arg(query.value(0).toInt());
      return false;
    }

    itemsByOrder[query.value(0).toInt()].emplace_back(menuItem, query.value(2).toInt(),
                                                      query.value(3).toInt());
  }

  if (!query.exec(QStringLiteral(
        "SELECT o.order_number, u.username, o.placed_at, "
        "       o.subtotal_cents, o.tax_cents, o.total_cents, "
        "       o.loyalty_points_used, o.account_credit_used_cents, "
        "       o.amount_charged_cents, o.loyalty_points_earned, "
        "       o.status, o.source, "
        "       o.cancelled_at, o.credit_refunded_cents, o.points_reversed, "
        "       o.picked_up_at "
        "FROM orders o JOIN users u ON u.user_id = o.customer_user_id "
        "ORDER BY o.order_number"))) {
    errorMessage = QStringLiteral("Could not read orders: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    int orderNumber = query.value(0).toInt();
    std::shared_ptr<Customer> customer = customers.value(query.value(1).toString().toLower());
    QDateTime placedAt = DatabaseFormats::timestampFromText(query.value(2).toString());
    OrderStatus status;
    OrderSource source;

    if (customer == nullptr || !placedAt.isValid() ||
        !DatabaseFormats::statusFromText(query.value(10).toString(), status) ||
        !DatabaseFormats::sourceFromText(query.value(11).toString(), source)) {
      errorMessage = QStringLiteral("Order %1 has invalid saved data.").arg(orderNumber);
      return false;
    }

    // orders are always paid in d1; the order constructor sets that itself
    auto order = std::make_shared<Order>(orderNumber, customer, placedAt,
                                         itemsByOrder[orderNumber],
                                         query.value(3).toInt(),
                                         query.value(4).toInt(),
                                         query.value(5).toInt(),
                                         query.value(6).toInt(),
                                         query.value(7).toInt(),
                                         query.value(8).toInt(),
                                         query.value(9).toInt(),
                                         status, source);

    // a cancelled order also records when it was cancelled and what was returned
    if (status == OrderStatus::Cancelled) {
      QDateTime cancelledAt = DatabaseFormats::timestampFromText(query.value(12).toString());

      if (!cancelledAt.isValid()) {
        errorMessage = QStringLiteral("Cancelled order %1 has no valid cancellation time.").arg(orderNumber);
        return false;
      }

      order->setCancellationDetails(cancelledAt, query.value(13).toInt(), query.value(14).toInt());
    }

    // orders picked up through the cashier record when; older history has none
    if (!query.value(15).isNull()) {
      QDateTime pickedUpAt = DatabaseFormats::timestampFromText(query.value(15).toString());

      if (status != OrderStatus::PickedUp || !pickedUpAt.isValid()) {
        errorMessage = QStringLiteral("Order %1 has an invalid pickup time.").arg(orderNumber);
        return false;
      }

      order->setPickedUpAt(pickedUpAt);
    }

    // addOrder also moves the next order number past the saved ones
    if (!orders.addOrder(order)) {
      errorMessage = QStringLiteral("Order %1 could not be added.").arg(orderNumber);
      return false;
    }
  }

  return true;
}

bool DatabaseLoader::loadQueues(const QSqlDatabase& db, OrderRepository& orders,
                                OrderQueue& kitchenQueue, PickupQueue& pickupQueue) {
  QSqlQuery query(db);

  // kitchen queue first, then pickup queue, each in the order orders joined it
  if (!query.exec(QStringLiteral("SELECT order_number FROM order_queue ORDER BY queue_position"))) {
    errorMessage = QStringLiteral("Could not read the kitchen queue: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    int orderNumber = query.value(0).toInt();

    // enqueue accepts only in-progress orders
    if (!kitchenQueue.enqueue(orders.findByOrderNumber(orderNumber))) {
      errorMessage = QStringLiteral("Order %1 cannot be in the kitchen queue.").arg(orderNumber);
      return false;
    }
  }

  if (!query.exec(QStringLiteral("SELECT order_number FROM pickup_queue ORDER BY queue_position"))) {
    errorMessage = QStringLiteral("Could not read the pickup queue: %1").arg(query.lastError().text());
    return false;
  }

  while (query.next()) {
    int orderNumber = query.value(0).toInt();

    // enqueue accepts only completed orders
    if (!pickupQueue.enqueue(orders.findByOrderNumber(orderNumber))) {
      errorMessage = QStringLiteral("Order %1 cannot be in the pickup queue.").arg(orderNumber);
      return false;
    }
  }

  // every current order must be waiting in its queue, or nobody could finish it
  for (const std::shared_ptr<Order>& order : orders.getAllOrders()) {
    bool missingFromKitchen = order->getStatus() == OrderStatus::InProgress &&
                              kitchenQueue.findByOrderNumber(order->getOrderNumber()) == nullptr;
    bool missingFromPickup = order->getStatus() == OrderStatus::Completed &&
                             pickupQueue.findByOrderNumber(order->getOrderNumber()) == nullptr;

    if (missingFromKitchen || missingFromPickup) {
      errorMessage = QStringLiteral("Order %1 is %2 but not in its queue.")
                       .arg(order->getOrderNumber())
                       .arg(orderStatusToString(order->getStatus()));
      return false;
    }
  }

  return true;
}
