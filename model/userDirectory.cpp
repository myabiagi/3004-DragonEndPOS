#include "userDirectory.h"
#include "customer.h"
#include "dataStore.h"
#include "staff.h"

UserDirectory::UserDirectory()
  : dataStore(nullptr) {
}

void UserDirectory::setDataStore(DataStore* store) { dataStore = store; }

const std::vector<std::shared_ptr<User>>& UserDirectory::getUsers() const {
  return users;
}

bool UserDirectory::addUser(const std::shared_ptr<User>& user) {
  if (user == nullptr)
    return false;

  QString newUsername = user->getUsername().trimmed();

  if (newUsername.isEmpty())
    return false;

  // usernames must be unique regardless of capitalization
  for (const std::shared_ptr<User>& existingUser : users) {
    if (existingUser->getUsername().trimmed().compare(newUsername, Qt::CaseInsensitive) == 0)
      return false;
  }

  users.push_back(user);
  return true;
}

std::shared_ptr<User> UserDirectory::findByUsernameOrId(const QString& input) const {
  QString searchText = input.trimmed();

  if (searchText.isEmpty())
    return nullptr;

  // check usernames first
  for (const std::shared_ptr<User>& user : users) {
    bool usernameMatches = user->getUsername().trimmed().compare(searchText, Qt::CaseInsensitive) == 0;

    if (usernameMatches)
      return user;
  }

  // then check ids: staff ids for staff, loyalty numbers for customers
  for (const std::shared_ptr<User>& user : users) {
    std::shared_ptr<Staff> staff = std::dynamic_pointer_cast<Staff>(user);
    std::shared_ptr<Customer> customer = std::dynamic_pointer_cast<Customer>(user);

    if (staff != nullptr &&
        staff->getStaffId().trimmed().compare(searchText, Qt::CaseInsensitive) == 0) {
      return user;
    }

    if (customer != nullptr && customer->getLoyaltyNumber().trimmed() == searchText)
      return user;
  }

  return nullptr;
}

bool UserDirectory::saveContact(const std::shared_ptr<Customer>& customer, const QString& email, const QString& homeAddress) {
  if (customer == nullptr || email.trimmed().isEmpty() || homeAddress.trimmed().isEmpty())
    return false;

  // only the existing registered customer may be updated
  if (findByUsernameOrId(customer->getUsername()) != customer)
    return false;

  return dataStore == nullptr || dataStore->saveCustomerContact(*customer, email, homeAddress);
}

bool UserDirectory::updateEmail(const std::shared_ptr<Customer>& customer, const QString& email) {
  QString trimmedEmail = email.trimmed();

  if (customer == nullptr || !saveContact(customer, trimmedEmail, customer->getHomeAddress()))
    return false;

  return customer->setEmail(trimmedEmail);
}

bool UserDirectory::updateHomeAddress(const std::shared_ptr<Customer>& customer, const QString& homeAddress) {
  QString trimmedAddress = homeAddress.trimmed();

  if (customer == nullptr || !saveContact(customer, customer->getEmail(), trimmedAddress))
    return false;

  return customer->setHomeAddress(trimmedAddress);
}
