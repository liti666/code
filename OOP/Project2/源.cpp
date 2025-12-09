#include <iostream>
#include <iomanip>
using namespace std;

// 多项式项结构
struct Term {
    double coef;   // 系数
    int exp;       // 指数
    Term* next;    // 指向下一个

    Term(double c = 0, int e = 0, Term* n = nullptr)
        : coef(c), exp(e), next(n) {
    }
};

// 多项式类
class Polynomial {
private:
    Term* head; // 头节点

public:
    Polynomial() { head = new Term(); }  // 初始化头节点
    ~Polynomial() { clear(); delete head; }

    // 清空多项式
    void clear() {
        Term* p = head->next;
        while (p) {
            Term* temp = p;
            p = p->next;
            delete temp;
        }
        head->next = nullptr;
    }

    // 在指定位置插入一项
    void insertTerm(double coef, int exp) {
        if (coef == 0) return;
        Term* p = head;
        while (p->next && p->next->exp > exp)
            p = p->next;
        if (p->next && p->next->exp == exp) {
            p->next->coef += coef;
            if (p->next->coef == 0) { // 系数为0则删除
                Term* temp = p->next;
                p->next = temp->next;
                delete temp;
            }
        }
        else {
            p->next = new Term(coef, exp, p->next);
        }
    }

    // 输入多项式
    void input() {
        int n;
        cout << "请输入多项式的项数: ";
        cin >> n;
        cout << "请依次输入每项的系数和指数，用空格分隔:\n";
        for (int i = 0; i < n; i++) {
            double c;
            int e;
            cin >> c >> e;
            insertTerm(c, e);
        }
    }

    // 打印多项式
    void print() const {
        Term* p = head->next;
        if (!p) { cout << "0"; return; }
        while (p) {
            cout << showpos << fixed << setprecision(2) << p->coef;
            cout << "x^" << noshowpos << p->exp << " ";
            p = p->next;
        }
        cout << endl;
    }

    // 多项式加法
    Polynomial add(const Polynomial& B) const {
        Polynomial C;
        Term* pa = head->next;
        Term* pb = B.head->next;
        while (pa || pb) {
            if (pb == nullptr || (pa && pa->exp > pb->exp)) {
                C.insertTerm(pa->coef, pa->exp);
                pa = pa->next;
            }
            else if (pa == nullptr || pb->exp > pa->exp) {
                C.insertTerm(pb->coef, pb->exp);
                pb = pb->next;
            }
            else {
                C.insertTerm(pa->coef + pb->coef, pa->exp);
                pa = pa->next;
                pb = pb->next;
            }
        }
        return C;
    }

    // 多项式减法
    Polynomial sub(const Polynomial& B) const {
        Polynomial D;
        Term* pa = head->next;
        Term* pb = B.head->next;
        while (pa || pb) {
            if (pb == nullptr || (pa && pa->exp > pb->exp)) {
                D.insertTerm(pa->coef, pa->exp);
                pa = pa->next;
            }
            else if (pa == nullptr || pb->exp > pa->exp) {
                D.insertTerm(-pb->coef, pb->exp);
                pb = pb->next;
            }
            else {
                D.insertTerm(pa->coef - pb->coef, pa->exp);
                pa = pa->next;
                pb = pb->next;
            }
        }
        return D;
    }
};

int main() {
    cout << "=== 一元多项式加减运算器 ===" << endl;

    Polynomial A, B;
    cout << "\n请输入多项式 A(x):\n";
    A.input();
    cout << "\n请输入多项式 B(x):\n";
    B.input();

    cout << "\nA(x) = ";
    A.print();
    cout << "B(x) = ";
    B.print();

    Polynomial C = A.add(B);
    cout << "\nC(x) = A(x) + B(x) = ";
    C.print();

    Polynomial D = A.sub(B);
    cout << "D(x) = A(x) - B(x) = ";
    D.print();

    return 0;
}