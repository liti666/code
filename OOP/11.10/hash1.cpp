#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include <iomanip>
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
        : phone(p), name(n), address(a) {}
    
    // getter函数
    string getPhone() const { return phone; }
    string getName() const { return name; }
    string getAddress() const { return address; }
    
    // 显示记录信息
    void display() const {
        cout << "电话: " << setw(15) << left << phone 
             << " 姓名: " << setw(20) << left << name 
             << " 地址: " << address << endl;
    }
    
    // 重载相等运算符
    bool operator==(const Record& other) const {
        return phone == other.phone && name == other.name;
    }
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
        unsigned long hash = 5381;  // 常用初始值
        for (char c : name) {
            hash = ((hash << 5) + hash) + c;  
        }
        return hash % TABLE_SIZE;
    }
    
    // 电话哈希函数
    int phoneHash(const string& phone) const {
        unsigned long hash = 0;
        for (char c : phone) {
            if (isdigit(c)) {
                hash = (hash * 131 + (c - '0')) % TABLE_SIZE;
            }
        }
        return hash % TABLE_SIZE;
    }
    
    // 插入记录到两个哈希表中
    void insertRecord(const Record& record) {
        insertByName(record);
        insertByPhone(record);
    }
    
    // 按姓名插入
    void insertByName(const Record& record) {
        int index = nameHash(record.getName());
        nameTable[index].push_back(record);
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
                return;  // 已存在，不插入
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) {
                cerr << "电话哈希表已满，无法插入记录:" << phone << endl;
                return;
            }
        }
        
        // 找到空位置，插入记录
        phoneTable[index] = record;
        phoneOccupied[index] = true;
    }
       
    // 按电话号码查找
    const Record* findByPhone(const string& phone) const {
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
    const Record* findByName(const string& name) const {
        int index = nameHash(name);
        
        // 在链表中查找
        for (const auto& record : nameTable[index]) {
            if (record.getName() == name) {
                return &record;
            }
        }
        return nullptr;  // 未找到
    }
    
    // 从文件加载数据
    bool loadFromFile(const string& fileName) {
        ifstream file(fileName);
        if (!file.is_open()) {
            cerr << "错误：无法打开文件 " << fileName << endl;
            return false;
        }
        
        string phone, name, address;
        int count = 0;
        
        while (getline(file, phone) && 
               getline(file, name) && 
               getline(file, address)) {
            // 跳过空行
            if (phone.empty() || name.empty()) continue;
            
            Record record(phone, name, address);
            insertRecord(record);
            count++;
        }
        
        file.close();
        return true;
    }
    
    
};

// 选择查询方式
void show() {
    cout << "请选择操作：" << endl;
    cout << "  1. 按电话号码查询" << endl;
    cout << "  2. 按姓名查询" << endl;
    cout << "  3. 退出程序" << endl;
    cout << "请输入选项 (1-3): ";
}

int main() {
    HashTable ht;
    const string dataFile = "data.txt";
    

    // 加载数据
    if (!ht.loadFromFile(dataFile)) {
        cerr << "程序终止" << endl;
        return 1;
    }
    
    // 交互式查询
    int choice;
    string input;
    
    while (true) {


       show();
       cin >> choice;
       cin.ignore(); // 清除输入缓冲区
        switch (choice) {
            case 1: {  // 按电话号码查询
                cout << "请输入电话号码: ";
                getline(cin, input);
                
                const Record* result = ht.findByPhone(input);
                if (result != nullptr) {
                    cout << "\n查询结果:" << endl;
                    result->display();
                } else {
                    cout << "未找到电话号码: " << input << endl;
                }
                break;
            }
            case 2: {  // 按姓名查询
                cout << "请输入姓名: ";
                getline(cin, input);
                
                const Record* result = ht.findByName(input);
                if (result != nullptr) {
                    cout << "\n查询结果:" << endl;
                    result->display();
                } else {
                    cout << "未找到姓名: " << input << endl;
                }
                break;
            }
            case 3:  // 退出程序    
                return 0;
            default:
                cout << "无效选项，请重新输入!" << endl;
        }
    }
    
    return 0;
}
