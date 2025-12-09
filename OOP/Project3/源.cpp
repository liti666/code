#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#pragma execution_character_set("utf-8")
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;



struct HTNode {
    char data;     // 字符
    double weight; // 权值
    int parent, left, right; // 父结点、左子结点、右子结点
};

struct HfmCode {
    char data;    // 字符
    string code;  // 对应的哈夫曼编码（0/1 字符串）
};

void SelectMin(const vector<HTNode>& HT, int n, int& s1, int& s2) {
    double min1 = 1e9, min2 = 1e9; // 初始为很大值
    s1 = s2 = -1;
    for (int i = 1; i <= n; i++) {
        // 仅选择尚未被合并（parent == 0）的结点
        if (HT[i].parent == 0) {
            if (HT[i].weight < min1) {
                // 当前成为新的最小，原最小退位为次小
                min2 = min1;
                s2 = s1;
                min1 = HT[i].weight;
                s1 = i;
            }
            else if (HT[i].weight < min2) {
                // 当前成为新的次小
                min2 = HT[i].weight;
                s2 = i;
            }
        }
    }
   
}

// 构造哈夫曼树
// - HT 在调用前应包含至少 n+1 大小以存放叶子结点
// - 构造后，HT[n+1 .. 2*n-1] 为内部结点，根结点索引为 2*n-1
void CreateHfmTree(vector<HTNode>& HT, int n) {
    int m = 2 * n - 1;
    HT.resize(m + 1); 
    // 初始化新增内部结点的父/左右字段
    for (int i = n + 1; i <= m; i++) {
        HT[i].parent = HT[i].left = HT[i].right = 0;
    }

    // 依次选取两个最小权值的结点合并，生成新的内部结点
    for (int i = n + 1; i <= m; i++) {
        int s1, s2;
        SelectMin(HT, i - 1, s1, s2); // 在当前已有结点中选择两个最小的
        // s1 或 s2 若为 -1 表示异常（例如输入 n < 2），此处未额外检查
        HT[s1].parent = HT[s2].parent = i;
        HT[i].left = s1;
        HT[i].right = s2;
        HT[i].weight = HT[s1].weight + HT[s2].weight;
    }
}

// 生成哈夫曼编码表
// - 对每个叶子（HT[1..n]）自下而上遍历到根，记录路径（左为 '0'，右为 '1'）
void CreateHfmCode(const vector<HTNode>& HT, vector<HfmCode>& HC, int n) {
    HC.clear();
    for (int i = 1; i <= n; i++) {
        HfmCode hc;
        hc.data = HT[i].data;
        string code;
        int c = i;
        int f = HT[c].parent;
        // 从叶子向上遍历至根（parent == 0）并构建编码（前插字符以保持从根到叶的顺序）
        while (f != 0) {
            if (HT[f].left == c)
                code = '0' + code; // 如果当前结点是父结点的左孩子，则在左侧记 0
            else
                code = '1' + code; // 否则为右孩子，记 1
            c = f;
            f = HT[c].parent;
        }
        hc.code = code;
        HC.push_back(hc);
    }
}

// 编码：将输入文本按 HC 表转为比特字符串
// - 对每个字符在 HC 中线性查找其编码（可优化为 map 或 unordered_map）
string Encode(const string& text, const vector<HfmCode>& HC) {
    string result;
    for (char ch : text) {
        for (auto& hc : HC) {
            if (hc.data == ch) {
                result += hc.code;
                break;
            }
        }
    }
    return result;
}

// 译码：从根（索引 m = 2*n-1）开始根据比特串向下遍历，遇到叶子输出字符
string Decode(const string& code, const vector<HTNode>& HT, int n) {
    string text;
    int m = 2 * n - 1;
    int p = m; // 根节点索引（构造时的最后一个内部结点）
    for (char bit : code) {
        if (bit == '0')
            p = HT[p].left;
        else
            p = HT[p].right;

        // 到达叶子节点（左右子节点为 0）
        if (HT[p].left == 0 && HT[p].right == 0) {
            text += HT[p].data;
            p = m; // 回到根继续译码下一个字符
        }
    }
    return text;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    int n;
    cout << "请输入字符集大小: ";
    cin >> n;

    // 为方便使用 1-based 索引，这里先分配 n*2 大小（后面 CreateHfmTree 会 resize）
    vector<HTNode> HT(n * 2);
    cout << "请输入字符及其权值(例如: a 0.1):\n";
    for (int i = 1; i <= n; i++) {
        cin >> HT[i].data >> HT[i].weight;
        HT[i].parent = HT[i].left = HT[i].right = 0; // 叶子结点父/子置 0（未合并）
    }

    CreateHfmTree(HT, n);

    vector<HfmCode> HC;
    CreateHfmCode(HT, HC, n);

    cout << "\n哈夫曼编码表:\n";
    for (auto& hc : HC)
        cout << hc.data << " : " << hc.code << endl;

    string text;
    cout << "\n请输入要编码的字符串: ";
    cin >> text;

    string code = Encode(text, HC);
    cout << "编码结果: " << code << endl;

    string decoded = Decode(code, HT, n);
    cout << "译码结果: " << decoded << endl;

    if (decoded == text)
        cout << "\n验证通过：原文与译文一致 ✅" << endl;
    else
        cout << "\n验证失败 ❌" << endl;

    return 0;
}