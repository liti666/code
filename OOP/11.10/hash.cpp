#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

// 记录类
class Record {
private:
    string phone;    // 电话号码
    string name;     // 用户名
    string address;  // 地址

public:
    // 构造函数
    Record(string p = "", string n = "", string a = "") 
        {
           this->phone = p;
           this->name = n;
           this->address = a;
        }   
    
    // getter函数
    string getPhone() const { 
        return phone;
     }
    string getName() const { 
        return name; 
    }
    string getAddress() const { 
        return address; 
    }
    
    // setter函数
    void setPhone(const string& p) {
         phone = p;
         }
    void setName(const string& n) { 
        name = n; 
    }
    void setAddress(const string& a) { 
        address = a; 
    }
    
    // 显示记录信息
    void display() const {
        cout << "电话: " << phone << ", 姓名: " << name << ", 地址: " << address << endl;
    }
    
    bool operator==(const Record& other) const {
        return phone == other.phone && name == other.name;//两个记录相等的条件
    }
};

// 哈希表节点类
class HashNode {
private:
    Record record;
    HashNode* next;

public:
    HashNode(const Record& r) : record(r), next(nullptr) {}
    
    // getter函数
    Record getRecord() const { return record; }
    HashNode* getNext() const { return next; }
    
    // setter函数
    void setNext(HashNode* nextNode) { next = nextNode; }
};

// 哈希表类
class HashTable {
private:
    static const int TABLE_SIZE = 100;  // 哈希表大小
    
    // 以姓名为关键字的哈希表
    vector<list<Record>> nameTable;
    
    // 以电话号码为关键字的哈希表
    vector<Record> phoneTable;
    vector<bool> phoneOccupied;

public:
    HashTable() {
        // 初始化姓名哈希表
        nameTable.resize(TABLE_SIZE);
        
        // 初始化电话哈希表
        phoneTable.resize(TABLE_SIZE);
        phoneOccupied.resize(TABLE_SIZE, false);
    }
    
    // 姓名哈希函数
    int nameHash(const string& name) const {
        int hash = 0;
        for (char c : name) {
            hash = (hash * 31 + c) % TABLE_SIZE;
        }
        return hash;
    }
    
    // 电话哈希函数
    int phoneHash(const string& phone) const {
        int hash = 0;
        for (char c : phone) {
            if (c >= '0' && c <= '9') {
                hash = (hash * 10 + (c - '0')) % TABLE_SIZE;
            }
        }
        return hash;
    }
    // 插入记录到两个哈希表中
    void insertRecord(const Record& record) {
        insertByName(record);
        insertByPhone(record);  
        cout << "插入成功！" << endl;
    }
    // 按姓名插入
    void insertByName(const Record& record) {
        int hash = nameHash(record.getName());
        nameTable[hash].push_back(record);
        cout << "插入成功！" << endl;
    }
    // 按电话插入
    void insertByPhone(const Record& record) {  
        string phone = record.getPhone();
        int index = phoneHash(phone);    
        int originalIndex = index;
        
        // 线性探查
        while (phoneOccupied[index]) {
            // 检查是否已存在相同的电话号码
            if (phoneTable[index].getPhone() == phone) {
                cout << "电话号码 " << phone << " 已存在，更新记录" << endl;
                phoneTable[index] = record;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) {
                cerr << "电话哈希表已满，无法插入记录!" << endl;
                return;
            }
        }
        
        // 找到空位置，插入记录
        phoneTable[index] = record;
        phoneOccupied[index] = true;
        cout << "电话号码 " << phone << " 插入成功，位置: " << index << endl;
    }
       
// 按电话号码查找
Record* findByPhone(const string& phone) {
    int index = phoneHash(phone);
    int originalIndex = index;
    
    // 线性探查查找
    while (phoneOccupied[index]) {
        if (phoneTable[index].getPhone() == phone) {
            return &phoneTable[index];
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == originalIndex) {
            break;  // 回到起点，停止查找
        }
    }
    return nullptr;  // 未找到
}

// 按姓名查找
Record* findByName(const string& name) {
    int index = nameHash(name);
    
    // 在链表中查找
    for (auto& record : nameTable[index]) {
        if (record.getName() == name) {
            return &record;
        }
    }
    return nullptr;  // 未找到
}
bool loadFromFile(const string& fileName) {
    ifstream file(fileName);
    
    if (!file.is_open()) {
        cout << "无法打开文件: " << fileName << endl;
        return false;
    }
    
    string phone, name, address;
    int count = 0;
    
    while (getline(file, phone) && getline(file, name) && getline(file, address)) {
        Record record(phone, name, address);
        insertRecord(record);  // 插入到哈希表中
        count++;
    }
    
    file.close();
    cout << "从文件加载了 " << count << " 条记录" << endl;
    return true;
    }
 void displayStatistics() const {
        cout << "\n=== 哈希表统计信息 ===" << endl;
        
        // 姓名哈希表统计
        int nameEntries = 0;
        int nameChains = 0;
        int maxChainLength = 0;
        
        for (const auto& chain : nameTable) {
            if (!chain.empty()) {
                nameEntries += chain.size();
                nameChains++;
                if (chain.size() > maxChainLength) {
                    maxChainLength = chain.size();
                }
            }
        }
        
        cout << "姓名哈希表（链地址法）:" << endl;
        cout << "  总记录数: " << nameEntries << endl;
        cout << "  非空链数: " << nameChains << endl;
        cout << "  平均链长: " << (nameChains > 0 ? (double)nameEntries / nameChains : 0) << endl;
        cout << "  最大链长: " << maxChainLength << endl;
        
        // 电话哈希表统计
        int phoneEntries = 0;
        for (bool occupied : phoneOccupied) {
            if (occupied) phoneEntries++;
        }
        
        cout << "电话哈希表（线性探查法）:" << endl;
        cout << "  总记录数: " << phoneEntries << endl;
        cout << "  装载因子: " << (double)phoneEntries / TABLE_SIZE << endl;
    }
};
int main() {
    HashTable ht;
    
    // 加载数据
    if (!ht.loadFromFile("data.txt")) {
        return 1;  // 文件加载失败
    }
    
    // 显示统计信息
    ht.displayStatistics();
    
    // 交互式查询
    string input;
    while (true) {
        cout << "\n请选择操作:" << endl;
        cout << "1. 按电话号码查询" << endl;
        cout << "2. 按姓名查询" << endl;
        cout << "3. 显示统计信息" << endl;
        cout << "4. 退出" << endl;
        cout << "请输入选择: ";
        
        getline(cin, input);
        
        if (input == "1") {
            cout << "请输入要查询的电话号码: ";
            string phone;
            getline(cin, phone);
            
            Record* result = ht.findByPhone(phone);
            if (result != nullptr) {
                cout << "查询结果: ";
                result->display();
            } else {
                cout << "未找到电话号码: " << phone << endl;
            }
        }
        else if (input == "2") {
            cout << "请输入要查询的姓名: ";
            string name;
            getline(cin, name);
            
            Record* result = ht.findByName(name);
            if (result != nullptr) {
                cout << "查询结果: ";
                result->display();
            } else {
                cout << "未找到姓名: " << name << endl;
            }
        }
        else if (input == "3") {
            ht.displayStatistics();
        }
        else if (input == "4") {
            break;
        }
        else {
            cout << "无效选择，请重新输入!" << endl;
        }
    }
    
    return 0;
}