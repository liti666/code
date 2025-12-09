#include <iostream>
using namespace std;

// 循环链表节点类
class Node {
private:
    int id;         // 人员编号
    int password;   // 密码
    Node* next;     // 下一个节点指针
    
public:
    // 构造函数
    Node(int id, int password) {
        this->id = id;
        this->password = password;
        this->next = nullptr;
    }
     // Getter函数
    int getId() const { return id; }
    int getPassword() const { return password; }
    Node* getNext() const { return next; }
    
    // Setter函数
    void setNext(Node* nextNode) { next = nextNode; }
};

// 约瑟夫环类
class JosephCircle {
private:
    Node* head;     // 链表头指针
    Node* tail;     // 链表尾指针
    int size;       // 链表大小

public:

    JosephCircle() {
        head = tail = nullptr;
        size = 0;
    }
    
    // 添加人员到环中
    void addPerson(int id, int password) {
        Node* newNode = new Node(id, password);
        if (head == nullptr) {
            head = tail = newNode;
            tail -> setNext(head); //
        } else {
            tail->setNext(newNode);// 尾节点指向新节点
            tail = newNode;// 更新尾节点
            tail->setNext(head);  // 指向头节点形成循环
        }
        size++;
    }
    
    void solveJoseph(int m) {
        if (head == nullptr) return;// 空链表直接返回
        
        Node* current = head;// 当前节点为头节点
        Node* prev = tail;  // 前一个节点为尾节点

        cout << "出列顺序: ";
        
        while (size > 0) {
            // 报数 m-1 次，找到第m个节点的前一个节点
            for (int i = 1; i < m; i++) {
                prev = current;// 记录前一个节点
                current = current->getNext();// 移动到下一个节点
            }
            cout << current->getId();// 输出出列人员编号
            m = current->getPassword();// 更新m值为当前出列人员的密码
            
            // 从链表中移除当前节点
            if (current == head) {
                head = head->getNext();
            }
            if (current == tail) {
                tail = prev;
            }
            prev->setNext(current->getNext());
            
            Node* toDelete = current;
            current = current->getNext() ;
            delete toDelete;
            size--;
        }
    }
    
    ~JosephCircle() {
        // 析构函数，释放所有节点
        if (head == nullptr) return;
        
        Node* current = head;
        while (size > 0) {
            Node* next = current->getNext() ;
            delete current;
            current = next;
            size--;
        }
    }
};


int main() {
    JosephCircle circle;
    
    // 测试
    cout << "请输入初始报数上限值n(不大于30):" << endl;
    int n,m;
    cin >> n;
    int passwords [30];
    cout << "请输入每个人的密码:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> passwords[i];
        circle.addPerson(i + 1, passwords[i]);
    }
    cout << "请输入m:" << endl;
    cin >> m;
    circle.solveJoseph(m);
    return 0;
}
/*
n = 7
3 1 7 2 4 8 4
m = 20
输出：
6, 1, 4, 7, 2, 3, 5
*/