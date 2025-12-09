#pragma once
#include <map>
#include <memory>
#include <string>
#include "User.h"
#include "Product.h"

class ShoppingSystem {
public:
    ShoppingSystem();

    // 用户管理
    void registerUser();
    void login();
    void logout();
    void changePassword();

    // 商品管理 (管理员)
    void addProduct();
    void deleteProduct();
    void modifyProduct();

    // 商品查询 (所有用户)
    void listProducts();
    void searchProduct();

    // 获取当前用户 
    User* getCurrentUser() const;

private:
    // 辅助函数
    void addProductInternal(const std::string& cat, const std::string& name, 
                            double price, const std::string& desc, int inv);
    bool isAdmin(); // 权限检查

    // 数据存储
    std::map<std::string, std::unique_ptr<User>> m_users; // 用户表
    std::map<int, Product> m_products;                    // 商品表
    
    User* m_currentUser; // 当前登录会话
    int m_nextProductId; // ID生成器
};