#ifndef ORDER_H
#define ORDER_H

#include "orderItem.h"

#include <QDateTime>
#include <QString>
#include <memory>
#include <vector>

class Customer;
class OrderQueue;

// order states used by current and historical orders
enum class OrderStatus {
  InProgress,
  Completed,
  PickedUp,
  Cancelled
};

// distinguish online and in-person orders in historical records
enum class OrderSource {
  Online,
  InPerson
};

class Order {
public:
  // create an order with its customer, items and payment information
  Order(int orderNumber, const std::shared_ptr<Customer>& customer,
        const QDateTime& placedAt, const std::vector<OrderItem>& items,
        int subtotalCents, int taxCents, int totalCents,
        int loyaltyPointsUsed, int accountCreditUsedCents,
        int amountChargedCents, int loyaltyPointsEarned,
        OrderStatus status, OrderSource source);

  // access order identification and customer information
  int getOrderNumber() const;
  std::shared_ptr<Customer> getCustomer() const;
  QString getCustomerName() const;
  QString getCustomerUsername() const;
  QDateTime getPlacedAt() const;
  QString getPlacedAtDisplayString() const;

  // access purchased items and payment information
  const std::vector<OrderItem>& getItems() const;
  int getSubtotalCents() const;
  int getTaxCents() const;
  int getTotalCents() const;
  int getLoyaltyPointsUsed() const;
  int getAccountCreditUsedCents() const;
  int getAmountChargedCents() const;
  int getLoyaltyPointsEarned() const;
  bool isPaid() const;

  // access order status and source
  OrderStatus getStatus() const;
  OrderSource getSource() const;

  // whether the customer can still cancel the order
  bool isCurrent() const;

  // access cancellation details; empty or zero unless the order was cancelled
  QDateTime getCancelledAt() const;
  QString getCancelledAtDisplayString() const;
  int getCreditRefundedCents() const;
  int getPointsReversed() const;

  // credit received on cancellation (amount charged returned as account credit)
  int getAccountCreditReceivedCents() const;

  // access when the customer collected the order; empty unless it was picked
  // up through the cashier
  QDateTime getPickedUpAt() const;
  QString getPickedUpAtDisplayString() const;

  // validate purchased items
  static bool areItemsValid(const std::vector<OrderItem>& items);

private:
  // only the class responsible for each status change may make it
  friend class OrderQueue;
  friend class PickupQueue;
  friend class OrderRepository;
  friend class DatabaseLoader;

  // complete an in-progress order (kitchen)
  bool complete();

  // mark a completed order as picked up (cashier)
  bool markPickedUp(const QDateTime& pickedUpAt);

  // cancel a paid online order that has not been picked up and record what was
  // returned
  bool cancel(const QDateTime& cancelledAt, int creditRefundedCents, int pointsReversed);

  // restore the saved cancellation and pickup details of an order
  void setCancellationDetails(const QDateTime& cancelledAt, int creditRefundedCents,
                              int pointsReversed);
  void setPickedUpAt(const QDateTime& pickedUpAt);

  int orderNumber;
  std::shared_ptr<Customer> customer;
  QDateTime placedAt;
  std::vector<OrderItem> items;

  int subtotalCents;
  int taxCents;
  int totalCents;
  int loyaltyPointsUsed;
  int accountCreditUsedCents;
  int amountChargedCents;
  int loyaltyPointsEarned;

  bool paid;
  OrderStatus status;
  OrderSource source;

  QDateTime cancelledAt;
  int creditRefundedCents;
  int pointsReversed;
  QDateTime pickedUpAt;
};

QString orderStatusToString(OrderStatus status);
QString orderSourceToString(OrderSource source);

#endif
