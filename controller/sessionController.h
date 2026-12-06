#ifndef SESSIONCONTROLLER_H
#define SESSIONCONTROLLER_H

#include "userDirectory.h"

#include <QString>
#include <memory>

class SessionController {
public:
    // use the application's existing user directory
    explicit SessionController(UserDirectory& userDirectory);

    // identify a user by username or id
    bool login(const QString& usernameOrId);

    // request updates to the active customer through the user directory
    bool updateCustomerEmail(const QString& email);
    bool updateCustomerHomeAddress(const QString& homeAddress);

    // end the current user session
    void logout();

    // return whether a user is currently logged in
    bool hasActiveUser() const;

    // return the currently logged-in user
    std::shared_ptr<User> getCurrentUser() const;

    // return the currently logged-in customer
    std::shared_ptr<Customer> getCurrentCustomer() const;

    // retrieve the active user's role
    bool getCurrentUserRole(UserRole& role) const;

private:
    UserDirectory& userDirectory;
    std::shared_ptr<User> currentUser;
};

#endif
