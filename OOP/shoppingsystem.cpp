#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <iomanip>
#include <ctime> 

using namespace std;


// 订单项快照
struct OrderItem {
    int productId;
    string productName;
    double priceSnapshot;
    int count;
};

// 订单状态枚举
enum class OrderStatus { Pending, Shipped, Received };

//商品类
class Product {
public:
    Product(int id, const string& category, const string& name, double price, const string& desc, int inventory)
        : m_id(id), m_category(category), m_name(name), m_price(price), m_description(desc), m_inventory(inventory) {}

    int getId() const { return m_id; }
    const string& getName() const { return m_name; }
    const string& getCategory() const { return m_category; }
    double getPrice() const { return m_price; }
    int getInventory() const { return m_inventory; }

    void setPrice(double price) { m_price = price; }
    void reduceInventory(int count) { m_inventory -= count; }

    void display() const {
        cout << "ID: " << left << setw(4) << m_id 
             << " | " << setw(15) << m_name 
             << " | 单价: ¥" << fixed << setprecision(2) << m_price 
             << " | 库存: " << m_inventory 
             << " | " << m_description << endl;
    }

private:
    int m_id;
    string m_category;
    string m_name;
    double m_price;
    string m_description;
    int m_inventory;
};

//订单类
class Order {
public:
// 构造函数
    Order(int orderId, const vector<OrderItem>& items, double total, const string& address)
        : m_orderId(orderId), m_items(items), m_totalAmount(total), m_address(address), m_status(OrderStatus::Pending) {
        m_createTime = time(nullptr); // 只记录时间用于显示
    }
    
    // 手动设置状态 (管理员发货 / 顾客收货)
    void setStatus(OrderStatus status) { m_status = status; }
    
    int getId() const { return m_orderId; }
    OrderStatus getStatus() const { return m_status; }

    string getStatusString() const {
        switch(m_status) {
            case OrderStatus::Pending: return "待发货"; // 等管理员操作
            case OrderStatus::Shipped: return "已发货"; // 等顾客操作
            case OrderStatus::Received: return "已签收"; // 终态
            default: return "未知";
        }
    }

    // 获取订单创建时间
    string getTimeString() const {
        char buf[80];
        struct tm* timeinfo = localtime(&m_createTime);
        strftime(buf, 80, "%Y-%m-%d %H:%M:%S", timeinfo);
        return string(buf);
    }

    void display() const {
        cout << "----------------------------------------" << endl;
        cout << "订单号: " << m_orderId << " [" << getStatusString() << "]" << endl;
        cout << "时间: " << getTimeString() << endl;
        cout << "地址: " << m_address << endl;
        cout << "包含商品:" << endl;
        for(const auto& item : m_items) {
            cout << "  - " << item.productName << " x" << item.count 
                 << " (购买价: " << item.priceSnapshot << ")" << endl;
        }
        cout << "总额: ¥" << fixed << setprecision(2) << m_totalAmount << endl;
    }

private:
    int m_orderId;// 订单编号
    vector<OrderItem> m_items;// 订单项列表
    double m_totalAmount;// 总金额
    string m_address;// 收货地址
    time_t m_createTime; // 创建时间
    OrderStatus m_status;// 订单状态
};

// 购物车类 
class ShoppingCart {
public:
    void addItem(int productId, int count) { m_items[productId] += count; }
    void setItemQuantity(int productId, int count) {
        if (count <= 0) m_items.erase(productId);
        else m_items[productId] = count;
    }
    void removeItem(int productId) { m_items.erase(productId); }
    void clear() { m_items.clear(); }
    const map<int, int>& getItems() const { return m_items; }
    bool hasItem(int productId) const { return m_items.count(productId); }
    int getQuantity(int productId) const {
        if (m_items.count(productId)) return m_items.at(productId);
        return 0;
    }
private:
    map<int, int> m_items; 
};

// 用户体系 
class User {
public:
    enum class Role { Customer, Admin };
    User(const string& username, const string& password)
        : m_username(username), m_password(password) {}
    virtual ~User() = default;

    const string& getUsername() const { return m_username; }
    bool checkPassword(const string& password) const { return m_password == password; }
    virtual Role getRole() const = 0;

protected:
    string m_username;
    string m_password;
};

class Customer : public User {
public:
    Customer(const string& username, const string& password)
        : User(username, password) {}
    
    Role getRole() const override { return Role::Customer; }
    ShoppingCart& getCart() { return m_cart; }
    
    void addOrder(const Order& order) { m_orders.push_back(order); }
    vector<Order>& getOrders() { return m_orders; } // 获取订单列表引用

private:
    ShoppingCart m_cart; 
    vector<Order> m_orders;
};

class Admin : public User {
public:
    Admin(const string& username, const string& password)
        : User(username, password) {}
    Role getRole() const override { return Role::Admin; }
};

// 商城系统类 
class ShoppingSystem {
public:
    ShoppingSystem() : m_currentUser(nullptr), m_nextProductId(1), m_nextOrderId(1001) {
        m_users["admin"] = make_unique<Admin>("admin", "admin123");
        addProductInternal("水果", "红富士苹果", 5.0, "山东烟台产", 100);
        addProductInternal("水果", "进口香蕉", 3.0, "菲律宾进口", 50);
        addProductInternal("电子", "无线鼠标", 50.0, "静音办公", 20);
        cout << "系统初始化完成。" << endl;
    }

    // 用户管理
    void registerUser() {
        cout << "用户名: "; string u; cin >> u;
        if (m_users.count(u)) { cout << "用户已存在。\n"; return; }
        cout << "密码: "; string p; cin >> p;
        m_users[u] = make_unique<Customer>(u, p);
        cout << "注册成功。\n";
    }

    void login() {
        if (m_currentUser) logout();
        cout << "用户名: "; string u; cin >> u; cout << "密码: "; string p; cin >> p;
        auto it = m_users.find(u);
        if (it != m_users.end() && it->second->checkPassword(p)) {
            m_currentUser = it->second.get();
            cout << "登录成功！\n";
        } else {
            cout << "登录失败。\n";
        }
    }

    void logout() { m_currentUser = nullptr; cout << "已注销。\n"; }

    // 商品管理 (管理员)
    void addProduct() {
        if (!isAdmin()) return;
        string name, cat, desc; double price; int inv;
        cout << "类别: "; cin >> cat; cout << "名称: "; cin >> name;
        cout << "价格: "; cin >> price; cout << "库存: "; cin >> inv; cout << "描述: "; cin >> desc;
        addProductInternal(cat, name, price, desc, inv);
        cout << "商品已上架。\n";
    }

    void listProducts() {
        cout << "\n--- 商品列表 ---" << endl;
        for (const auto& pair : m_products) pair.second.display();
        cout << "----------------" << endl;
    }

    // 购物车
    void addToCart() {
        Customer* cust = getLoggedInCustomer(); if (!cust) return;
        listProducts();
        cout << "ID: "; int pid; cin >> pid;
        if (!m_products.count(pid)) { cout << "不存在。\n"; return; }
        cout << "数量: "; int count; cin >> count;
        if (count <= 0 || count > m_products.at(pid).getInventory()) { cout << "库存不足。\n"; return; }
        cust->getCart().addItem(pid, count);
        cout << "已加入。\n";
    }

    void viewCart() {
        Customer* cust = getLoggedInCustomer(); if (!cust) return;
        const auto& items = cust->getCart().getItems();
        if (items.empty()) { cout << "空。\n"; return; }
        double total = 0;
        cout << "\n--- 购物车 ---" << endl;
        for (const auto& item : items) {
            if (m_products.count(item.first)) {
                auto& p = m_products.at(item.first);
                cout << p.getName() << " x" << item.second << " = " << p.getPrice() * item.second << endl;
                total += p.getPrice() * item.second;
            }
        }
        cout << "总计: " << total << endl;
    }

    // 核心交易
    void checkout(const map<int, int>& itemsToBuy, bool fromCart) {
        Customer* cust = getLoggedInCustomer(); if (!cust) return;// 未登录
        if (itemsToBuy.empty()) { cout << "无商品。\n"; return; }

        double totalAmount = 0.0;
        vector<OrderItem> orderItems;

        //检查库存
        for (const auto& pair : itemsToBuy) {
            int pid = pair.first; int count = pair.second;
            if (!m_products.count(pid)) { cout << "商品 " << pid << " 不存在或已下架。\n"; return; }
            Product& product = m_products.at(pid);// 获取商品
            if (count > product.getInventory()) { cout << "商品 " << product.getName() << " 库存不足。\n"; return; }
            totalAmount += product.getPrice() * count;// 计算总额
            orderItems.push_back({pid, product.getName(), product.getPrice(), count});// 记录订单项
        }

        // 交易
        cout << "总额: " << totalAmount << "。请输入地址: "; string addr; cin >> addr;
        for (const auto& item : itemsToBuy) m_products.at(item.first).reduceInventory(item.second);
        
        Order newOrder(m_nextOrderId++, orderItems, totalAmount, addr);
        cust->addOrder(newOrder);
        
        if (fromCart) cust->getCart().clear();
        cout << "订单生成！订单号: " << newOrder.getId() << " (状态: 待发货)\n";
    }

    void buyFromProductList() {
        listProducts(); cout << "ID: "; int id; cin >> id;
        if (!m_products.count(id)) return;
        cout << "数量: "; int n; cin >> n;
        map<int, int> t; t[id] = n;
        checkout(t, false);
    }

    void buyFromCart() {
        Customer* cust = getLoggedInCustomer(); if (!cust) return;// 未登录
        viewCart();
        cout << "确认购买? (y/n): "; char c; cin >> c;
        if (c == 'y') checkout(cust->getCart().getItems(), true);
    }

    // 顾客：查看/收货
    void viewMyOrders() {
        Customer* cust = getLoggedInCustomer(); if (!cust) return;
        vector<Order>& orders = cust->getOrders();// 获取订单
        if (orders.empty()) { cout << "无订单。\n"; return; }
        
        cout << "\n=== 我的订单 ===" << endl;
        for (auto& order : orders) order.display();

        cout << "\n输入订单号以确认收货 (0退出): "; int oid; cin >> oid;
        if (oid != 0) {
            for (auto& order : orders) {
                if (order.getId() == oid) {
                    if (order.getStatus() == OrderStatus::Shipped) {
                        order.setStatus(OrderStatus::Received);
                        cout << "确认收货成功！\n";
                    } else if (order.getStatus() == OrderStatus::Pending) {
                        cout << "商家还未发货，无法收货。\n";
                    } else {
                        cout << "该订单已完成。\n";
                    }
                    return;
                }
            }
            cout << "未找到该订单。\n";
        }
    }

    // 管理订单发货
    void adminShipOrder() {
        if (!isAdmin()) return;

        cout << "\n=== 待发货订单管理 ===" << endl;
        bool hasPending = false;

        // 遍历所有用户，查找所有顾客的订单
        for (auto& u_pair : m_users) {
            Customer* cust = dynamic_cast<Customer*>(u_pair.second.get());// 转换为顾客
            if (cust) {
                // 遍历该顾客的所有订单
                for (auto& order : cust->getOrders()) {
                    if (order.getStatus() == OrderStatus::Pending) {
                        cout << "用户 [" << cust->getUsername() << "] ";
                        order.display();
                        hasPending = true;
                    }
                }
            }
        }

        if (!hasPending) {
            cout << "当前没有待发货的订单。\n";
            return;
        }

        cout << "\n请输入要发货的订单号 (0取消): ";
        int oid; cin >> oid;
        if (oid == 0) return;

        // 再次遍历查找并修改状态
        for (auto& u_pair : m_users) {
            Customer* cust = dynamic_cast<Customer*>(u_pair.second.get());
            if (cust) {
                for (auto& order : cust->getOrders()) {
                    if (order.getId() == oid) {
                        if (order.getStatus() == OrderStatus::Pending) {
                            order.setStatus(OrderStatus::Shipped);
                            cout << "订单 " << oid << " 发货成功！\n";
                        } else {
                            cout << "该订单不需要发货。\n";
                        }
                        return;
                    }
                }
            }
        }
        cout << "未找到订单号 " << oid << "。\n";
    }

    User* getCurrentUser() const { return m_currentUser; }

private:
    Customer* getLoggedInCustomer() {
        if (!m_currentUser || m_currentUser->getRole() != User::Role::Customer) {
            cout << "需登录顾客账号。\n"; return nullptr;
        }
        return dynamic_cast<Customer*>(m_currentUser);
    }
    void addProductInternal(const string& c, const string& n, double p, const string& d, int i) {
        m_products.emplace(m_nextProductId, Product(m_nextProductId, c, n, p, d, i));
        m_nextProductId++;
    }
    bool isAdmin() { return m_currentUser && m_currentUser->getRole() == User::Role::Admin; }

    map<string, unique_ptr<User>> m_users;
    map<int, Product> m_products;
    User* m_currentUser;
    int m_nextProductId;
    int m_nextOrderId;
};

void showMenu(User* user) {
    cout << "\n========== 购物系统  ==========" << endl;
    if (user) cout << "用户: " << user->getUsername() << endl;
    
    cout << "1.注册 2.登录 3.注销" << endl;
    cout << "4.商品表 5.加购物车 6.看购物车" << endl;
    cout << "--- 交易功能 ---" << endl;
    cout << "7.直接购买 8.购物车结算 9.我的订单" << endl;

    if (user && user->getRole() == User::Role::Admin) {
        cout << "--- 管理员 ---" << endl;
        cout << "10.上架商品 11. 订单发货" << endl;
    }
    cout << "0.退出 | 请选择: ";
}

int main() {
    ShoppingSystem sys;
    int c;
    while(true) {
        showMenu(sys.getCurrentUser());
        if(!(cin >> c)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        switch(c) {
            case 1: sys.registerUser(); break;
            case 2: sys.login(); break;
            case 3: sys.logout(); break;
            case 4: sys.listProducts(); break;
            case 5: sys.addToCart(); break;
            case 6: sys.viewCart(); break;
            case 7: sys.buyFromProductList(); break;
            case 8: sys.buyFromCart(); break;
            case 9: sys.viewMyOrders(); break;
            
            case 10: sys.addProduct(); break;
            case 11: sys.adminShipOrder(); break; 
            
            case 0: return 0;
            default: cout << "无效。\n";
        }
    }
}