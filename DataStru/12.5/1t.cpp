#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm> 
#include <string>

using namespace std;
string FILENAME = "dataflie.txt";
 void generateDataFile(size_t count) {
    ofstream outFile(FILENAME);
    if (!outFile) {
        cerr << "错误：无法创建文件 " << FILENAME << std::endl;
        return;
    }
    for (size_t i = 0; i < count; ++i) {
        outFile << rand() % 1000 + 1 << " ";
    }
    cout << "已生成包含 " << count << " 个随机整数的文件。" << endl;
}
vector<int> loadDataFromFile() {
    vector<int> data;
    ifstream inFile(FILENAME);
    
    if (!inFile) {
        cerr << "错误：无法打开文件 " << FILENAME << endl;
        return data;
    }

    int value;
    while (inFile >> value) {
        data.push_back(value);
    }
    
    return data;
}
// 顺序查找
int sequentialSearch(const vector<int>& data, int target) {
    for (size_t i = 0; i < data.size(); ++i) {
        if (data[i] == target) {
            return i;
        }
    }
    return -1; // 未找到
}
// 非递归折半查找
int nonebinarySearch(const vector<int>& data, int target) {
    int left = 0;
    int right = data.size()- 1; 

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (data[mid] == target) {
            return mid;
        } else if (data[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1; 
        }
    }
    return -1;
}

//递归折半查找
int binarySearch(const vector<int>& data, int target, int left, int right) {
    if (left > right) return -1;// 递归结束条件

    int mid = left + (right - left) / 2;
    if (data[mid] == target) {
        return mid;
    } else if (data[mid] < target) {
        return binarySearch(data, target, mid + 1, right);
    } else {
        return binarySearch(data, target, left, mid - 1); 
    }
}
void printResult(const string& method, int index) {
    if (index != -1) {
        cout << "[" << method << "] 查找成功，元素下标为: " << index << endl;
    } else {
        cout << "[" << method << "] 查找失败，未找到该元素。" << endl;
    }
}

int main() {
    generateDataFile(20);
    vector<int> numbers = loadDataFromFile();
    cout << "原始数据: ";
    for (int n : numbers) cout << n << " ";
    cout << "\n-----------------------------------" << endl;
    int target;
    cout << "请输入要查找的整数: ";
    if (!(cin >> target)) return 0; // 输入检查

    int seqIndex = sequentialSearch(numbers, target);
    printResult("顺序查找", seqIndex);

    cout << "\n-----------------------------------" << endl;

    sort(numbers.begin(), numbers.end());
    cout << "数据已排序: ";
    for (int n : numbers) cout << n << " ";
    cout << "\n-----------------------------------" << endl;
    
    // 非递归折半查找
    int a = nonebinarySearch(numbers, target);
    printResult("折半查找(非递归)", a);

    // 递归折半查找
    int b = binarySearch(numbers, target, 0, numbers.size() - 1);
    printResult("折半查找(递归)  ", b);

    return 0;
}