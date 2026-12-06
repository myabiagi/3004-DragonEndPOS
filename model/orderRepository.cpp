#include "orderRepository.h"
#include "customer.h"

#include <algorithm>
#include <limits>
#include <QtGlobal>

// initialization and database restoration

OrderRepository::OrderRepository()
  : nextOrderNumber(1), dataStore(nullptr) {
}

void OrderRepository::setDataStore(DataStore* store) { dataStore = store; }

bool OrderRepository::restoreOrder(const std::shared_ptr<Order>& order) {
  if (!canAddOrder(order))
    return false;

  storeOrder(order);
  return true;
}

// order validation and storage

bool OrderRepository::canAddOrder(const std::shared_ptr<Order>& order) const {
  if (order == nullptr || order->getOrderNumber() <= 0 ||
      order->getOrderNumber() == std::numeric_limits<int>::max() ||
      order->getCustomer() == nullptr || !order->isPaid() ||
      !order->getPlacedAt().isValid() || !Order::areItemsValid(order->getItems()))
    return false;

  if (findByOrderNumber(order->getOrderNumber()) != nullptr)
    return false;

  return !order->isCurrent() || !hasCurrentOrder(order->getCustomerUsername());
}

void OrderRepository::storeOrder(const std::shared_ptr<Order>& order) {
  orders.push_back(order);

  // keep generated numbers above historical order numbers
  if (order->getOrderNumber() >= nextOrderNumber)
    nextOrderNumber = order->getOrderNumber() + 1;
}

// order lifecycle operations

bool OrderRepository::addOnlineOrder(const std::shared_ptr<Order>& order) {
  if (!canAddOrder(order) || order->getSource() != OrderSource::Online ||
      order->getStatus() != OrderStatus::InProgress)
    return false;

  std::shared_ptr<Customer> customer = order->getCustomer();
  int pointsUsed = order->getLoyaltyPointsUsed();
  int creditUsed = order->getAccountCreditUsedCents();

  if (pointsUsed < 0 || creditUsed < 0 ||
      pointsUsed > customer->getLoyaltyPoints() ||
      creditUsed > customer->getAccountCreditCents())
    return false;

  orders.reserve(orders.size() + 1);

  if (dataStore == nullptr ||
      !dataStore->saveNewOrder(*order, customer->getLoyaltyPoints() - pointsUsed, customer->getAccountCreditCents() - creditUsed))
    return false;

  // the validated deductions and insertion cannot fail in the single-user app
  customer->deductLoyaltyPoints(pointsUsed);
  customer->deductAccountCredit(creditUsed);
  storeOrder(order);
  return true;
}

bool OrderRepository::completeOrder(int orderNumber) {
  std::shared_ptr<Order> order = findByOrderNumber(orderNumber);

  if (order == nullptr || order->getCustomer() == nullptr ||
      !order->isPaid() || order->getStatus() != OrderStatus::InProgress)
    return false;

  std::shared_ptr<Customer> customer = order->getCustomer();
  int earned = order->getLoyaltyPointsEarned();

  if (earned < 0 || earned > std::numeric_limits<int>::max() - customer->getLoyaltyPoints())
    return false;

  int pointsAfter = customer->getLoyaltyPoints() + earned;

  if (dataStore == nullptr || !dataStore->saveCompletedOrder(*order, pointsAfter))
    return false;

  // the new status automatically moves the order to the pickup queue
  order->complete();
  customer->addLoyaltyPoints(earned);
  return true;
}

bool OrderRepository::markOrderPickedUp(int orderNumber, const QDateTime& pickedUpAt) {
  std::shared_ptr<Order> order = findByOrderNumber(orderNumber);

  if (order == nullptr || !order->isPaid() ||
      order->getStatus() != OrderStatus::Completed || !pickedUpAt.isValid())
    return false;

  if (dataStore == nullptr || !dataStore->savePickedUpOrder(*order, pickedUpAt))
    return false;

  order->markPickedUp(pickedUpAt);
  return true;
}

bool OrderRepository::cancelCurrentOnlineOrder(const QString& customerUsername, const QDateTime& cancelledAt) {
  std::shared_ptr<Order> order = getCurrentOrder(customerUsername);

  if (order == nullptr || order->getCustomer() == nullptr || !order->isPaid() ||
      order->getSource() != OrderSource::Online || !cancelledAt.isValid())
    return false;

  std::shared_ptr<Customer> customer = order->getCustomer();

  // earned points were credited only if the order reached completed
  int pointsReversed = order->getStatus() == OrderStatus::Completed ? order->getLoyaltyPointsEarned() : 0;
  int pointsUsed = order->getLoyaltyPointsUsed();
  int creditUsed = order->getAccountCreditUsedCents();
  int amountCharged = order->getAmountChargedCents();

  if (pointsReversed < 0 || pointsUsed < 0 || creditUsed < 0 || amountCharged < 0)
    return false;

  // check the amounts before saving so neither the balance updates nor the
  // status change can fail after the transaction has committed
  qint64 restoredPoints = static_cast<qint64>(customer->getLoyaltyPoints()) + pointsUsed;
  qint64 pointsAfter = restoredPoints - pointsReversed;
  qint64 creditRefunded = static_cast<qint64>(amountCharged) + creditUsed;
  qint64 creditAfter = static_cast<qint64>(customer->getAccountCreditCents()) + creditRefunded;
  const int maximum = std::numeric_limits<int>::max();

  if (pointsAfter < 0 || restoredPoints > maximum || creditAfter > maximum)
    return false;

  if (dataStore == nullptr ||
      !dataStore->saveCancelledOrder(*order, cancelledAt, static_cast<int>(creditRefunded),
                                     pointsReversed, static_cast<int>(pointsAfter),
                                     static_cast<int>(creditAfter)))
    return false;

  order->cancel(cancelledAt, static_cast<int>(creditRefunded), pointsReversed);
  customer->addLoyaltyPoints(pointsUsed);
  customer->deductLoyaltyPoints(pointsReversed);
  customer->addAccountCredit(static_cast<int>(creditRefunded));
  return true;
}

// order queries

std::shared_ptr<Order> OrderRepository::findByOrderNumber(int orderNumber) const {
  for (const std::shared_ptr<Order>& order : orders) {
    if (order->getOrderNumber() == orderNumber)
      return order;
  }

  return nullptr;
}

std::shared_ptr<Order> OrderRepository::getCurrentOrder(const QString& customerUsername) const {
  for (const std::shared_ptr<Order>& order : orders) {
    bool sameCustomer = order->getCustomerUsername().compare(customerUsername, Qt::CaseInsensitive) == 0;

    bool isCurrent = order->getStatus() == OrderStatus::InProgress || order->getStatus() == OrderStatus::Completed;

    if (sameCustomer && isCurrent)
      return order;
  }

  return nullptr;
}

std::vector<std::shared_ptr<Order>> OrderRepository::getOrderHistory(const QString& customerUsername) const {
  std::vector<std::shared_ptr<Order>> history;

  for (const std::shared_ptr<Order>& order : orders) {
    bool sameCustomer = order->getCustomerUsername().compare(customerUsername, Qt::CaseInsensitive) == 0;

    bool isHistorical = order->getStatus() == OrderStatus::PickedUp || order->getStatus() == OrderStatus::Cancelled;

    if (sameCustomer && isHistorical)
      history.push_back(order);
  }

  // show the newest historical orders first
  std::sort(history.begin(), history.end(),
            [](const std::shared_ptr<Order>& a, const std::shared_ptr<Order>& b) {
              if (a->getPlacedAt() == b->getPlacedAt())
                return a->getOrderNumber() > b->getOrderNumber();

              return a->getPlacedAt() > b->getPlacedAt();
            });

  // only return five without deleting older stored orders
  if (history.size() > 5)
    history.resize(5);

  return history;
}

const std::vector<std::shared_ptr<Order>>& OrderRepository::getAllOrders() const {
  return orders;
}

// order management

bool OrderRepository::hasCurrentOrder(const QString& customerUsername) const {
  return getCurrentOrder(customerUsername) != nullptr;
}

int OrderRepository::generateOrderNumber() {
  if (nextOrderNumber == std::numeric_limits<int>::max())
    return 0;

  int generatedNumber = nextOrderNumber;
  nextOrderNumber++;
  return generatedNumber;
}
