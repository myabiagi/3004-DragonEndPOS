#ifndef DATASTORE_H
#define DATASTORE_H

class Customer;
class Order;

// saves model changes to permanent storage. each method is called before the
// in-memory model changes, so a false result leaves both sides unchanged
class DataStore {
public:
  virtual ~DataStore() = default;

  // save a new order, its items and the customer's balances after paying
  virtual bool saveNewOrder(const Order& order,
                            int customerLoyaltyPoints,
                            int customerAccountCreditCents) = 0;

  // mark an order completed and save the customer's points after crediting it
  virtual bool saveCompletedOrder(const Order& order, int customerLoyaltyPoints) = 0;

  // save the customer's email and home address
  virtual bool saveCustomerContact(const Customer& customer) = 0;
};

#endif
