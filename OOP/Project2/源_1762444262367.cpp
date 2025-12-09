//设计一个多项式计算器
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Polynomial {
private:
    int n;              // 多项式的项数
    float coef[100];    // 系数
    int expo[100];      // 指数

public:
    // 显式定义默认构造函数
    Polynomial() {
        n = 0;
    }

    // 带参数的构造函数
    Polynomial(int n, float c[], int e[]) {
        this->n = n;
        for (int i = 0; i < n; i++) {
            coef[i] = c[i];
            expo[i] = e[i];
        }
    }

    // 输入多项式
    void input() {
        cout << "请输入多项式的项数：";
        cin >> n;
        for (int i = 0; i < n; i++) {
            cout << "请输入第" << i + 1 << "项的系数和指数：";
            cin >> coef[i] >> expo[i];
        }
    }

    // 输出多项式
    void output() {
        cout << "多项式为：";
        for (int i = 0; i < n; i++) {
            cout << coef[i] << "x^" << expo[i];
            if (i != n - 1) {
                cout << " + ";
            }
        }
        cout << endl;
    }
};

int main() {
    Polynomial poly1, poly2;
    cout << "请输入第一个多项式：" << endl;
    poly1.input();
    cout << "请输入第二个多项式：" << endl;
    poly2.input();
    poly1.output();
    poly2.output();
    // 计算两个多项式的和（后续可扩展）
    return 0;
}