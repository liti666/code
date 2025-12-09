#include "User.h"

using namespace std;


User::User(const string& username, const string& password)
    : m_username(username), m_password(password) {}

const string& User::getUsername() const { return m_username; }

bool User::checkPassword(const string& password) const {
    return m_password == password;
}

void User::setPassword(const string& newPassword) {
    m_password = newPassword;
}

//Customer
Customer::Customer(const string& username, const string& password)
    : User(username, password) {}

User::Role Customer::getRole() const { return Role::Customer; }

//Admin
Admin::Admin(const string& username, const string& password)
    : User(username, password) {}

User::Role Admin::getRole() const { return Role::Admin; }