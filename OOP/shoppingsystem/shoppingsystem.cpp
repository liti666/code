#include "ShoppingSystem.h"
#include <iostream>
#include <algorithm> 

using namespace std;

ShoppingSystem::ShoppingSystem() : m_currentUser(nullptr), m_nextProductId(1) {
    // 预设管理员
    m_users["admin"] = make_unique<Admin>("admin", "admin123");
    
    // 预设商品数据 
    addProductInternal("水果", "红富士苹果", 5.5, "山东烟台产，脆甜多汁", 100);
    addProductInternal("水果", "进口香蕉", 3.8, "菲律宾进口，软糯香甜", 50);
    addProductInternal("电子", "无线鼠标", 59.9, "静音办公，续航持久", 20);
    
    cout << "系统初始化完成 " << endl;
}

// 用户管理实现

// 注册新用户 (默认顾客)
void ShoppingSystem::registerUser() {
    cout << "请输入用户名: ";
    string username; cin >> username;
    if (m_users.count(username)) {
        cout << "错误：用户名已存在。" << endl; return;
    }
    cout << "请输入密码: ";
    string password; cin >> password;
    m_users[username] = make_unique<Customer>(username, password);
    cout << "注册成功！" << endl;
}
// 登录
void ShoppingSystem::login() {
    if (m_currentUser) logout();// 先注销当前用户
    cout << "用户名: "; string u; cin >> u;
    cout << "密码: "; string p; cin >> p;
    auto it = m_users.find(u);
    if (it != m_users.end() && it->second->checkPassword(p)) {
        m_currentUser = it->second.get();
        cout << "登录成功！" << endl;
    } else {
        cout << "登录失败！" << endl;
    }
}

void ShoppingSystem::logout() {
    if (m_currentUser) {
        cout << "用户 " << m_currentUser->getUsername() << " 已注销。" << endl;
        m_currentUser = nullptr;
    }
}

void ShoppingSystem::changePassword() {
    if (!m_currentUser) { cout << "请先登录。" << endl; return; }
    if (m_currentUser->getRole() == User::Role::Admin) {
        cout << "管理员无法在此修改密码。" << endl; return;
    }
    cout << "旧密码: "; string oldP; cin >> oldP;
    if (m_currentUser->checkPassword(oldP)) {
        cout << "新密码: "; string newP; cin >> newP;
        m_currentUser->setPassword(newP);
        cout << "密码修改成功。" << endl;
    } else {
        cout << "旧密码错误。" << endl;
    }
}

//  商品管理实现 (Admin)

void ShoppingSystem::addProduct() {
    if (!isAdmin()) return;

    cout << "\n--- 添加新商品 ---" << endl;
    string name, category, desc;
    double price;
    int inventory;

    cout << "类别: "; cin >> category;
    cout << "名称: "; cin >> name;
    cout << "价格: "; cin >> price;
    cout << "库存: "; cin >> inventory;
    cout << "描述: "; cin >> desc;

    addProductInternal(category, name, price, desc, inventory);
    cout << "商品添加成功！" << endl;
}

void ShoppingSystem::deleteProduct() {
    if (!isAdmin()) return;
    cout << "请输入要删除的商品ID: ";
    int id; cin >> id;
    if (m_products.erase(id)) {
        cout << "商品 ID " << id << " 已删除。" << endl;
    } else {
        cout << "错误：未找到 ID 为 " << id << " 的商品。" << endl;
    }
}

void ShoppingSystem::modifyProduct() {
    if (!isAdmin()) return;
    cout << "请输入要修改的商品ID: ";
    int id; cin >> id;
    auto it = m_products.find(id);
    if (it == m_products.end()) {
        cout << "错误：未找到商品。" << endl; return;
    }

    Product& p = it->second;
    cout << "当前: " << p.getName() << " (¥" << p.getPrice() << ")" << endl;
    cout << "修改: 1.价格 2.库存 3.名称 4.描述 0.取消: ";
    int choice; cin >> choice;

    switch (choice) {
        case 1: { double v; cout << "新价格: "; cin >> v; p.setPrice(v); break; }
        case 2: { int v; cout << "新库存: "; cin >> v; p.setInventory(v); break; }
        case 3: { string v; cout << "新名称: "; cin >> v; p.setName(v); break; }
        case 4: { string v; cout << "新描述: "; cin >> v; p.setDescription(v); break; }
        case 0: return;
        default: cout << "无效选择。" << endl;
    }
    cout << "更新完成。" << endl;
}

// 商品查询实现 (所有用户) 
void ShoppingSystem::listProducts() {
    cout << "\n--- 商品列表 ---" << endl;
    if (m_products.empty()) { cout << "暂无此商品。" << endl; return; }
    for (const auto& pair : m_products) {
        pair.second.display();
    }
}

void ShoppingSystem::searchProduct() {
    cout << "请输入关键字 (名称/类别/ID): ";
    string keyword; cin >> keyword;
    cout << "\n 搜索结果 " << endl;
    bool found = false;

    for (const auto& pair : m_products) {
        const Product& p = pair.second;
        bool idMatch = false;
        try { if (stoi(keyword) == p.getId()) idMatch = true; } catch (...) {}


        if (idMatch || 
            p.getName() == keyword ||          
            p.getCategory() == keyword) {    
            p.display();
            found = true;
}
    }
    if (!found) cout << "未找到相关商品。" << endl;
}

User* ShoppingSystem::getCurrentUser() const { return m_currentUser; }

//辅助函数 

void ShoppingSystem::addProductInternal(const string& cat, const string& name, 
                                        double price, const string& desc, int inv) {
    m_products.emplace(m_nextProductId, Product(m_nextProductId, cat, name, price, desc, inv));
    m_nextProductId++;
}

bool ShoppingSystem::isAdmin() {
    if (m_currentUser && m_currentUser->getRole() == User::Role::Admin) return true;
    cout << "权限拒绝：仅限管理员。" << endl;
    return false;
}