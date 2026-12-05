#ifndef DATASTORE_H
#define DATASTORE_H

class Customer;
class MenuItem;
class Order;
class QDateTime;
class QString;

class DataStore {
public:
  virtual ~DataStore() = default;

  // save a new order, its items and the customer's balances after paying
  virtual bool saveNewOrder(const Order& order, int customerLoyaltyPoints, int customerAccountCreditCents) = 0;

  // mark an order completed and save the customer's points after crediting it
  virtual bool saveCompletedOrder(const Order& order, int customerLoyaltyPoints) = 0;

  // mark a completed order picked up at the given time
  virtual bool savePickedUpOrder(const Order& order, const QDateTime& pickedUpAt) = 0;

  // mark an order cancelled with what was returned, save the customer's balances afterwards
  virtual bool saveCancelledOrder(const Order& order, const QDateTime& cancelledAt, int creditRefundedCents,
                                  int pointsReversed, int customerLoyaltyPoints, int customerAccountCreditCents) = 0;

  // save the customer's email and home address
  virtual bool saveCustomerContact(const Customer& customer, const QString& email, const QString& homeAddress) = 0;

  // save a new price for a menu item; past orders keep the price they paid
  virtual bool saveMenuItemPrice(const MenuItem& item, int priceCents) = 0;
};

#endif
