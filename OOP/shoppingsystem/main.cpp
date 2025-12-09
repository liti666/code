#include <iostream>
#include "ShoppingSystem.h"

using namespace std;

void showMainMenu(User* user) {
    cout << "\n========== 网上购物系统 ==========" << endl;
    if (user) {
        cout << "当前用户: " << user->getUsername() 
             << (user->getRole() == User::Role::Admin ? " [管理员]" : " [顾客]") << endl;
    } else {
        cout << "当前状态: 访客" << endl;
    }
    cout << "---------------------------------------" << endl;
    cout << "1. 注册 (顾客)" << endl;
    cout << "2. 登录" << endl;
    cout << "3. 注销" << endl;
    cout << "---------------------------------------" << endl;
    cout << "4. 浏览商品列表" << endl;
    cout << "5. 搜索商品 " << endl;
    
    if (user && user->getRole() == User::Role::Admin) {
        cout << "---------------------------------------" << endl;
        cout << "6. [管理] 添加商品" << endl;
        cout << "7. [管理] 修改商品" << endl;
        cout << "8. [管理] 删除商品" << endl;
    }
    if (user && user->getRole() == User::Role::Customer) {
        cout << "---------------------------------------" << endl;
        cout << "9. 修改密码" << endl;
    }
    
    cout << "0. 退出系统" << endl;
    cout << "请选择: ";
}

int main() {
    ShoppingSystem system;
    int choice;

    while (true) {
        showMainMenu(system.getCurrentUser());
        
        if (!(cin >> choice)) {
            cout << "无效输入，请输入数字。" << endl;
            cin.clear(); cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: system.registerUser(); break;
            case 2: system.login(); break;
            case 3: system.logout(); break;
            case 4: system.listProducts(); break;
            case 5: system.searchProduct(); break;
            case 6: system.addProduct(); break;
            case 7: system.modifyProduct(); break;
            case 8: system.deleteProduct(); break;
            case 9: system.changePassword(); break;
            case 0: cout << "再见！" << endl; return 0;
            default: cout << "无效选择。" << endl;
        }
    }
    return 0;
}