#pragma once
#include <string>

//  基类 User 
class User {
public:
    enum class Role { Customer, Admin };

    User(const std::string& username, const std::string& password);
    virtual ~User() = default;

    const std::string& getUsername() const;
    bool checkPassword(const std::string& password) const;
    void setPassword(const std::string& newPassword);

    virtual Role getRole() const = 0; // 纯虚函数

protected:
    std::string m_username;
    std::string m_password;
};

//  派生类 Customer 
class Customer : public User {
public:
    Customer(const std::string& username, const std::string& password);
    Role getRole() const override;
};

//  派生类 Admin
class Admin : public User {
public:
    Admin(const std::string& username, const std::string& password);
    Role getRole() const override;
};