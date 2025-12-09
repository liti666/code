//设计一个多项式计算器
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Polynomial {
private:
    int n;        //多项式的项数
    float* coef;  //系数指针
    int* expo;    //指数指针

public:
    // 默认构造函数
    Polynomial() {
        n = 0;
        coef = nullptr;
        expo = nullptr;
    }

    // 带参数的构造函数
    Polynomial(int n) {
        this->n = n;
        if (n > 0) {
            coef = new float[n];
            expo = new int[n];
        } else {
            coef = nullptr;
            expo = nullptr;
        }
    }

    // 拷贝构造函数
    Polynomial(const Polynomial& other) {
        n = other.n;
        if (n > 0) {
            coef = new float[n];
            expo = new int[n];
            for (int i = 0; i < n; i++) {
                coef[i] = other.coef[i];
                expo[i] = other.expo[i];
            }
        } else {
            coef = nullptr;
            expo = nullptr;
        }
    }

    // 赋值运算符重载
    Polynomial& operator=(const Polynomial& other) {
        if (this != &other) {  // 防止自我赋值
            // 释放原有内存
            delete[] coef;
            delete[] expo;

            n = other.n;
            if (n > 0) {
                coef = new float[n];
                expo = new int[n];
                for (int i = 0; i < n; i++) {
                    coef[i] = other.coef[i];
                    expo[i] = other.expo[i];
                }
            } else {
                coef = nullptr;
                expo = nullptr;
            }
        }
        return *this;
    }

    // 析构函数
    ~Polynomial() {
        delete[] coef;
        delete[] expo;
    }

    //输入多项式
    void input() {
        cout << "请输入多项式的项数：";
        cin >> n;
        
        // 释放原有内存并重新分配
        delete[] coef;
        delete[] expo;
        
        if (n > 0) {
            coef = new float[n];
            expo = new int[n];
            for (int i = 0; i < n; i++) {
                cout << "请输入第" << i + 1 << "项的系数和指数：";
                cin >> coef[i] >> expo[i];
            }
        } else {
            coef = nullptr;
            expo = nullptr;
        }
    }

    //输出多项式
    void output() const {
        cout << "多项式为：";
        bool first = true;
        for (int i = 0; i < n; i++) {
            if (coef[i] == 0) continue;  // 跳过系数为0的项

            if (!first && coef[i] > 0) {
                cout << " + ";
            } else if (coef[i] < 0) {
                cout << (first ? "" : " - ");
                cout << (-coef[i]);  // 输出绝对值
            } else {
                cout << (first ? "" : " + ");
                cout << coef[i];
            }

            if (expo[i] == 0) {
                if (first && coef[i] > 0) cout << coef[i];
            } else if (expo[i] == 1) {
                cout << "x";
            } else {
                cout << "x^" << expo[i];
            }

            first = false;
        }
        if (first) cout << "0";  // 如果所有系数都为0，则输出0
        cout << endl;
    }

    // 获取项数
    int getN() const {
        return n;
    }

    // 获取指定位置的系数
    float getCoef(int index) const {
        if (index >= 0 && index < n) {
            return coef[index];
        }
        return 0;
    }

    // 获取指定位置的指数
    int getExpo(int index) const {
        if (index >= 0 && index < n) {
            return expo[index];
        }
        return 0;
    }

    // 设置指定位置的系数
    void setCoef(int index, float value) {
        if (index >= 0 && index < n) {
            coef[index] = value;
        }
    }

    // 设置指定位置的指数
    void setExpo(int index, int value) {
        if (index >= 0 && index < n) {
            expo[index] = value;
        }
    }

    //计算两个多项式的和
    Polynomial add(const Polynomial& poly2) const {
        Polynomial poly3;
        int i = 0, j = 0, k = 0;
        int resultTerms = 0;

        // 计算结果多项式的最大可能项数
        resultTerms = n + poly2.n;
        poly3.n = resultTerms;
        poly3.coef = new float[resultTerms];
        poly3.expo = new int[resultTerms];

        int actualTerms = 0;
        while (i < n && j < poly2.n) {
            if (expo[i] > poly2.expo[j]) {
                poly3.coef[actualTerms] = coef[i];
                poly3.expo[actualTerms] = expo[i];
                i++;
                actualTerms++;
            } else if (expo[i] < poly2.expo[j]) {
                poly3.coef[actualTerms] = poly2.coef[j];
                poly3.expo[actualTerms] = poly2.expo[j];
                j++;
                actualTerms++;
            } else {  // expo[i] == poly2.expo[j]
                float sum = coef[i] + poly2.coef[j];
                if (sum != 0) {  // 只有系数不为0时才保留该项
                    poly3.coef[actualTerms] = sum;
                    poly3.expo[actualTerms] = expo[i];
                    actualTerms++;
                }
                i++;
                j++;
            }
        }

        // 处理剩余项
        while (i < n) {
            poly3.coef[actualTerms] = coef[i];
            poly3.expo[actualTerms] = expo[i];
            i++;
            actualTerms++;
        }

        while (j < poly2.n) {
            poly3.coef[actualTerms] = poly2.coef[j];
            poly3.expo[actualTerms] = poly2.expo[j];
            j++;
            actualTerms++;
        }

        // 调整实际项数
        poly3.n = actualTerms;
        return poly3;
    }

    //计算两个多项式的差
    Polynomial subtract(const Polynomial& poly2) const {
        Polynomial poly3;
        int i = 0, j = 0, k = 0;
        int resultTerms = 0;

        // 计算结果多项式的最大可能项数
        resultTerms = n + poly2.n;
        poly3.n = resultTerms;
        poly3.coef = new float[resultTerms];
        poly3.expo = new int[resultTerms];

        int actualTerms = 0;
        while (i < n && j < poly2.n) {
            if (expo[i] > poly2.expo[j]) {
                poly3.coef[actualTerms] = coef[i];
                poly3.expo[actualTerms] = expo[i];
                i++;
                actualTerms++;
            } else if (expo[i] < poly2.expo[j]) {
                poly3.coef[actualTerms] = -poly2.coef[j];  // 减法取负值
                poly3.expo[actualTerms] = poly2.expo[j];
                j++;
                actualTerms++;
            } else {  // 指数相等，系数相减
                float diff = coef[i] - poly2.coef[j];
                if (diff != 0) {  // 只有系数不为0时才保留该项
                    poly3.coef[actualTerms] = diff;
                    poly3.expo[actualTerms] = expo[i];
                    actualTerms++;
                }
                i++;
                j++;
            }
        }

        // 处理第一个多项式剩余项
        while (i < n) {
            poly3.coef[actualTerms] = coef[i];
            poly3.expo[actualTerms] = expo[i];
            i++;
            actualTerms++;
        }

        // 处理第二个多项式剩余项（注意取负值）
        while (j < poly2.n) {
            poly3.coef[actualTerms] = -poly2.coef[j];  // 减法操作，需要取负值
            poly3.expo[actualTerms] = poly2.expo[j];
            j++;
            actualTerms++;
        }

        // 调整实际项数
        poly3.n = actualTerms;
        return poly3;
    }
};

int main() {
    Polynomial poly1, poly2;
    cout << "请输入第一个多项式：" << endl;
    poly1.input();
    cout << "请输入第二个多项式：" << endl;
    poly2.input();
    
    cout << "\n输入的多项式：" << endl;
    poly1.output();
    poly2.output();
    
    cout << "\n两个多项式的和为：" << endl;
    Polynomial sum = poly1.add(poly2);
    sum.output();
    
    cout << "\n两个多项式的差为（第一个 - 第二个）：" << endl;
    Polynomial diff = poly1.subtract(poly2);
    diff.output();

    return 0;
}