#ifndef USERDIRECTORY_H
#define USERDIRECTORY_H

#include "user.h"

#include <memory>
#include <vector>

class Customer;
class DataStore;

class UserDirectory {
public:
  UserDirectory();

  // attach the shared data store after loading users
  void setDataStore(DataStore* store);

  // add a user if their username is unique
  bool addUser(const std::shared_ptr<User>& user);

  // find a user by username, staff id or customer loyalty number
  std::shared_ptr<User> findByUsernameOrId(const QString& input) const;

  // save proposed contact details before updating the existing customer
  bool updateEmail(const std::shared_ptr<Customer>& customer, const QString& email);
  bool updateHomeAddress(const std::shared_ptr<Customer>& customer, const QString& homeAddress);

  // access all registered users without copying the collection
  const std::vector<std::shared_ptr<User>>& getUsers() const;

private:
  bool saveContact(const std::shared_ptr<Customer>& customer, const QString& email,const QString& homeAddress);

  std::vector<std::shared_ptr<User>> users;
  DataStore* dataStore;
};

#endif
