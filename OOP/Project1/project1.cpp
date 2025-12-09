#include <iostream>
using namespace std;

// 单链表类：使用面向对象实现
class LinkedList {
private:
    // 链表节点结构
    struct Node {
        int data;
        Node* next;
        
        Node(int d = 0, Node* n = nullptr) : data(d), next(n) {}
    };

    Node* head;  // 链表头指针

    // 清空链表
    void clear() {
        Node* p = head;
        while (p) {
            Node* temp = p;
            p = p->next;
            delete temp;
        }
        head = nullptr;
    }

    // 复制链表
    void copy(const Node* src) {
        head = nullptr;
        Node* tail = nullptr;
        Node* p = const_cast<Node*>(src);
        
        while (p) {
            Node* newNode = new Node(p->data);
            if (!head) {
                head = newNode;
                tail = head;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
            p = p->next;
        }
    }

public:
    // 构造函数
    LinkedList() : head(nullptr) {}
    
    // 析构函数
    ~LinkedList() {
        clear();
    }
    
    // 拷贝构造函数
    LinkedList(const LinkedList& other) {
        copy(other.head);
    }
    
    // 赋值运算符
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            copy(other.head);
        }
        return *this;
    }

    // 创建链表（从输入读取）
    void createFromInput() {
        clear();
        Node* tail = nullptr;
        int x;

        cout << "Please input end with -1: ";
        while (cin >> x && x != -1) {
            Node* newNode = new Node(x, nullptr);
            
            if (!head) {
                head = newNode;
                tail = head;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
    }

    // 打印链表
    void print() const {
        Node* p = head;
        while (p) {
            cout << p->data << " ";
            p = p->next;
        }
        cout << endl;
    }

    // 冒泡排序
    void bubbleSort() {
        if (!head) {
            return;
        }

        bool swapped;
        Node* p;
        Node* last = nullptr;

        do {
            swapped = false;
            p = head;
            while (p->next != last) {
                if (p->data > p->next->data) {
                    swap(p->data, p->next->data);
                    swapped = true;
                }
                p = p->next;
            }
            last = p;
        } while (swapped);
    }

    // 添加元素到链表末尾
    void append(int value) {
        Node* newNode = new Node(value, nullptr);
        
        if (!head) {
            head = newNode;
        } else {
            Node* tail = head;
            while (tail->next) {
                tail = tail->next;
            }
            tail->next = newNode;
        }
    }

    // 获取链表长度
    int length() const {
        int count = 0;
        Node* p = head;
        while (p) {
            count++;
            p = p->next;
        }
        return count;
    }

    // 判断是否为空
    bool isEmpty() const {
        return head == nullptr;
    }
};

int main() {
    // 创建单链表对象
    LinkedList list;

    // 1. 从输入创建链表
    list.createFromInput();

    // 2. 输出原始链表
    cout << "list1: ";
    list.print();

    // 3. 排序
    list.bubbleSort();

    // 4. 输出排序后链表
    cout << "list2: ";
    list.print();

    return 0;
}
