#include <iostream>
#include <vector>

using namespace std;


struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(NULL), right(NULL) {}
};


class BinarySearchTree {
private:
    Node* root;

    // 插入
    void insertNode(Node*& t, int val) {
        if (t == NULL) {
            t = new Node(val); // 创建新节点
        } else if (val < t->data) {
            insertNode(t->left, val);
        } else if (val > t->data) {
            insertNode(t->right, val);
        }
    
    }

    // 查找
    bool searchNode(Node* t, int val) {
        if (t == NULL) return false;
        if (val == t->data) return true;
        
        if (val < t->data) {
            return searchNode(t->left, val);
        } else {
            return searchNode(t->right, val);
        }
    }

    // 删除 
    void removeNode(Node*& t, int val) {
        if (t == NULL) return; // 没找到

        if (val < t->data) {
            removeNode(t->left, val);
        } else if (val > t->data) {
            removeNode(t->right, val);
        } else {
            if (t->left != NULL && t->right != NULL) {
                // 在右子树中找到最小节点（中序后继）
                Node* minNode = t->right;
                while (minNode->left != NULL) {
                    minNode = minNode->left;
                }
                // 用后继节点的值覆盖当前节点
                t->data = minNode->data;
                // 递归删除后继节点
                removeNode(t->right, minNode->data);
            } 
            // 只有一个孩子或没有孩子
            else {
                Node* oldNode = t;
                t = (t->left != NULL) ? t->left : t->right;
                delete oldNode; 
            }
        }
    }

    // 中序遍历
    void inOrder(Node* t) {
        if (t == NULL) return;
        inOrder(t->left);
        cout << t->data << " ";
        inOrder(t->right);
    }

    // 销毁树
    void destroyTree(Node*& t) {
        if (t != NULL) {
            destroyTree(t->left);
            destroyTree(t->right);
            delete t;
            t = NULL;
        }
    }

public:
    // 构造函数
    BinarySearchTree() {
        root = NULL;
    }

    // 析构函数
    ~BinarySearchTree() {
        destroyTree(root);
    }

    void insert(int val) {
        insertNode(root, val);
    }
    void buildFromSequence(const vector<int>& data) {
        destroyTree(root); 
        for (size_t i = 0; i < data.size(); i++) {
            insert(data[i]);
        }
    }

    //查找
    void search(int val) {
        if (searchNode(root, val)) {
            cout << "查找 " << val << ": 成功" << endl;
        } else {
            cout << "查找 " << val << ": 失败" << endl;
        }
    }

    // 删除
    void remove(int val) {
        removeNode(root, val);
    }

    //中序遍历输出
    void printInOrder() {
        cout << "中序遍历: ";
        inOrder(root);
        cout << endl;
    }
};
int main() {
    BinarySearchTree bst;
    cout << "测试数据: 5 4 2 1 7 3 6" << endl;
    vector<int> data1;
    data1.push_back(5); data1.push_back(4); data1.push_back(2);
    data1.push_back(1); data1.push_back(7); data1.push_back(3);
    data1.push_back(6);

    bst.buildFromSequence(data1);
    bst.printInOrder();

    // 查找
    bst.search(7);
    bst.search(99); // 应该失败

    // 删除
    cout << "删除节点 5 " << endl;
    bst.remove(5);
    bst.printInOrder();

    cout << endl;
    cout << "测试数据:1 2 3 4 5 6 7" << endl;
    vector<int> data2;
    for (int i = 1; i <= 7; i++) data2.push_back(i);

    bst.buildFromSequence(data2);
    bst.printInOrder();
    

    cout << "删除节点 1 " << endl;
    bst.remove(1);
    bst.printInOrder();

    return 0;
}