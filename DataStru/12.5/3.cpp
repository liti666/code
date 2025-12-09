#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// 哈希表
const int TABLE_SIZE = 19;
const string DATA_FILE = "data.txt";

// 定义记录结构
struct Record {
    string phone;
    string username;
    string address;

    // 构造函数
    Record(string p, string u, string a) : phone(p), username(u), address(a) {}
};

// 链表节点结构 
struct Node {
    Record* record; // 指向数据的指针
    Node* next;     // 链表下一节点

    Node(Record* r) : record(r), next(NULL) {}
};

class NameHashTable {
private:
    // 指针数组
    Node* buckets[TABLE_SIZE];

    // 哈希函数：针对字符串
    int hashFunc(string key) {
        int sum = 0;
        for (size_t i = 0; i < key.length(); i++) {
            sum = (sum * 31 + key[i]) % TABLE_SIZE;
        }
        return sum;
    }

public:
    NameHashTable() {
        // 初始化所有桶为空
        for (int i = 0; i < TABLE_SIZE; i++) {
            buckets[i] = NULL;
        }
    }

    // 析构函数：释放链表内存
    ~NameHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Node* current = buckets[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp; // 释放节点内存 
            }
        }
    }

    // 插入
    void insert(Record* rec) {
        int index = hashFunc(rec->username);
        

        Node* newNode = new Node(rec);
        newNode->next = buckets[index];
        buckets[index] = newNode;
    }

    // 查找
    Record* search(string name) {
        int index = hashFunc(name);
        Node* current = buckets[index];

        // 遍历链表
        while (current != NULL) {
            if (current->record->username == name) {
                return current->record; // 找到返回
            }
            current = current->next;
        }
        return NULL; // 未找到
    }

    // 调试打印
    void printDebug() {
        cout << "姓名哈希表 (拉链法):" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "  Bucket " << setw(2) << i << ": ";
            Node* curr = buckets[i];
            while (curr != NULL) {
                cout << "[" << curr->record->username << "] -> ";
                curr = curr->next;
            }
            cout << "NULL" << endl;
        }
    }
};


class PhoneHashTable {
private:
    // 使用 Record 指针数组。NULL 表示空槽位
    Record* table[TABLE_SIZE];

    // 哈希函数
    int hashFunc(string key) {
        unsigned int sum = 0;
        for (size_t i = 0; i < key.length(); i++) {
            sum = (sum * 10 + (key[i] - '0')) % TABLE_SIZE;
        }
        return sum;
    }

public:
    PhoneHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = NULL;
        }
    }

    // 线性探测插入
    bool insert(Record* rec) {
        int index = hashFunc(rec->phone);
        int startIndex = index;

        // 寻找空位
        while (table[index] != NULL) {
            if (table[index]->phone == rec->phone) return false;

            // 线性探测下一位
            index = (index + 1) % TABLE_SIZE;

            
            if (index == startIndex) {
                cout << "错误：电话哈希表已满！" << endl;
                return false;
            }
        }

        // 找到空位，放入指针
        table[index] = rec;
        return true;
    }

    // 线性探测查找
    Record* search(string phone) {
        int index = hashFunc(phone);
        int startIndex = index;

        while (table[index] != NULL) {
            if (table[index]->phone == phone) {
                return table[index]; // 找到
            }

            index = (index + 1) % TABLE_SIZE;

            if (index == startIndex || table[index] == NULL) {
                break;
            }
        }
        return NULL;
    }

    // 调试打印
    void printDebug() {
        cout << "[调试] 电话哈希表 (线性探测):" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "  Slot " << setw(2) << i << ": ";
            if (table[i] != NULL) {
                cout << "[" << table[i]->phone << "]";
            } else {
                cout << "(Empty)";
            }
            cout << endl;
        }
    }
};


void generateDataFile() {
    ofstream file(DATA_FILE.c_str());
    if (!file) return;
    // 写入测试数据
    file << "13800138001 Alice Beijing" << endl;
    file << "13912345678 Bob Shanghai" << endl;
    file << "13766668888 Charlie Guangzhou" << endl;
    file << "15011112222 Dave Shenzhen" << endl;
    file << "13800138002 Frank Chengdu" << endl;
    file.close();
    cout << "已生成数据文件 " << DATA_FILE << endl;
}

int main() {
    generateDataFile();

    vector<Record*> allRecords; 

    NameHashTable nameIndex;
    PhoneHashTable phoneIndex;

  
    ifstream inFile(DATA_FILE.c_str());
    if (!inFile) {
        cerr << "无法打开文件!" << endl;
        return 1;
    }

    string p, u, a;
    while (inFile >> p >> u >> a) {
        
        Record* newRec = new Record(p, u, a);
        allRecords.push_back(newRec); // 保存指针以便最后释放

        // 插入到两个哈希表中
        nameIndex.insert(newRec);
        phoneIndex.insert(newRec);
    }
    inFile.close();
    

    // 打印
    cout << "--------------------------------------------" << endl;
    nameIndex.printDebug();
    cout << endl;
    phoneIndex.printDebug();
    cout << "--------------------------------------------" << endl;

    // 交互查询
    while (true) {
        cout << "\n请选择查找方式 (1:按姓名, 2:按电话, 0:退出): ";
        int choice;
        if (!(cin >> choice) || choice == 0) break;

        Record* result = NULL;

        if (choice == 1) {
            string name;
            cout << "请输入用户名: ";
            cin >> name;
            result = nameIndex.search(name);
        } else if (choice == 2) {
            string phone;
            cout << "请输入电话号码: ";
            cin >> phone;
            result = phoneIndex.search(phone);
        }

        if (result != NULL) {
            cout << ">>> 查找成功! 记录信息:\n";
            cout << "    姓名: " << result->username << endl;
            cout << "    电话: " << result->phone << endl;
            cout << "    地址: " << result->address << endl;
        } else {
            cout << ">>> 查找失败: 未找到记录。" << endl;
        }
    }

    for (size_t i = 0; i < allRecords.size(); i++) {
        delete allRecords[i];
    }

    return 0;
}