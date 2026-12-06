#include "sessionController.h"
#include "customer.h"

SessionController::SessionController(UserDirectory& userDirectory)
    : userDirectory(userDirectory), currentUser(nullptr) {
}

bool SessionController::login(const QString& usernameOrId) { // clear any previous session before trying to identify another user
    logout();

    std::shared_ptr<User> matchingUser = userDirectory.findByUsernameOrId(usernameOrId);

    if (matchingUser == nullptr)
        return false;

    currentUser = matchingUser;
    return true;
}

bool SessionController::updateCustomerEmail(const QString& email) {
    return userDirectory.updateEmail(getCurrentCustomer(), email);
}

bool SessionController::updateCustomerHomeAddress(const QString& homeAddress) {
    return userDirectory.updateHomeAddress(getCurrentCustomer(), homeAddress);
}

void SessionController::logout() { // this ends the session but does not delete the user from the directory
    currentUser.reset();
}

bool SessionController::hasActiveUser() const {
    return currentUser != nullptr;
}

std::shared_ptr<User> SessionController::getCurrentUser() const {
    return currentUser;
}

std::shared_ptr<Customer> SessionController::getCurrentCustomer() const {
    return std::dynamic_pointer_cast<Customer>(currentUser);
}

bool SessionController::getCurrentUserRole(UserRole& role) const {
    if (currentUser == nullptr)
        return false;

    role = currentUser->getRole();
    return true;
}
