#ifndef DATASTORE_H
#define DATASTORE_H

class Customer;
class MenuItem;
class Order;
class QDateTime;

// saves model changes to permanent storage. each method is called before the
// in-memory model changes and saves every record it touches in one step, so a
// false result leaves both sides unchanged
class DataStore {
public:
  virtual ~DataStore() = default;

  // save a new order, its items, the customer's balances after paying and the
  // order's place at the back of the kitchen queue
  virtual bool saveNewOrder(const Order& order,
                            int customerLoyaltyPoints,
                            int customerAccountCreditCents) = 0;

  // mark an order completed, save the customer's points after crediting it and
  // move it from the kitchen queue to the pickup queue
  virtual bool saveCompletedOrder(const Order& order, int customerLoyaltyPoints) = 0;

  // mark a completed order picked up at the given time and remove it from the
  // pickup queue
  virtual bool savePickedUpOrder(const Order& order, const QDateTime& pickedUpAt) = 0;

  // mark an order cancelled with what was returned, save the customer's
  // balances afterwards and remove the order from any queue
  virtual bool saveCancelledOrder(const Order& order,
                                  const QDateTime& cancelledAt,
                                  int creditRefundedCents,
                                  int pointsReversed,
                                  int customerLoyaltyPoints,
                                  int customerAccountCreditCents) = 0;

  // save the customer's email and home address
  virtual bool saveCustomerContact(const Customer& customer) = 0;

  // save a new price for a menu item; past orders keep the price they paid
  virtual bool saveMenuItemPrice(const MenuItem& item, int priceCents) = 0;
};

#endif
