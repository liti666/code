#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;


// 哈夫曼树节点
struct HTNode {
    char data;       // 字符
    double weight;   // 权值
    int parent;      // 父节点下标
    int lchild;      // 左孩子下标
    int rchild;      // 右孩子下标
};
      
vector<HTNode> HuffmanTree;
vector<string> HuffmanCode;
int n; // 字符集大小

// 文件名定义
const string FILE_TREE = "hfmTree.txt";
const string FILE_TO_TRAN = "ToBeTran.txt";
const string FILE_CODE = "CodeFile.txt";
const string FILE_TEXT = "TextFile.txt";


// 辅助函数：在 HT[1...k] 中选择两个权值最小且 parent 为 0 的节点
// s1 为最小的下标，s2 为次小的下标，k 为当前节点总数
void Select(int k, int &s1,int &s2) {
    double min1 = 1e9, min2 = 1e9; // 初始化为无穷大
    s1 = s2 = 0;

    for (int i = 1; i <= k; ++i) {
        if (HuffmanTree[i].parent == 0) { // 选没有父节点的
            if (HuffmanTree[i].weight < min1) {// 找到更小的
                min2 = min1;
                s2 = s1;
                min1 = HuffmanTree[i].weight;// 更新最小值
                s1 = i;
            } else if (HuffmanTree[i].weight < min2) {
                min2 = HuffmanTree[i].weight;
                s2 = i;
            }
        }
    }
}

//  初始化，建立哈夫曼树
void Initialization() {
    cout << "请输入字符集大小 n: ";
    cin >> n;

    int m = 2 * n - 1; // 总节点数
    HuffmanTree.assign(m + 1, { '\0', 0, 0, 0, 0 }); // 初始化数组

    cout << "请输入 " << n << " 个字符及其权值 :" << endl;
    for (int i = 1; i <= n; ++i) {
        cin >> HuffmanTree[i].data >> HuffmanTree[i].weight;
    }

    // 构建哈夫曼树
    for (int i = n + 1; i <= m; ++i) {
        int s1, s2;
        Select(i - 1, s1, s2); // 挑出两个最小的

        HuffmanTree[s1].parent = i;// 设置父节点
        HuffmanTree[s2].parent = i;
        HuffmanTree[i].lchild = s1;
        HuffmanTree[i].rchild = s2;
        HuffmanTree[i].weight = HuffmanTree[s1].weight + HuffmanTree[s2].weight;
    }

    // 保存到文件 hfmTree.txt
    ofstream outFile(FILE_TREE);
    if (!outFile) {
        cerr << "无法创建文件 " << FILE_TREE << endl;
        return;
    }
    for (int i = 1; i <= m; ++i) {
        // 用 # 表示非叶子节点
        char c = (HuffmanTree[i].data == '\0') ? '#' : HuffmanTree[i].data;
        outFile << c << " " << HuffmanTree[i].weight << " " 
                << HuffmanTree[i].parent << " " 
                << HuffmanTree[i].lchild << " " 
                << HuffmanTree[i].rchild << endl;
    }
    outFile.close();
}

// 生成哈夫曼编码
void GenerateCodes() {
    HuffmanCode.assign(n + 1, "");// 初始化编码数组
    for (int i = 1; i <= n; ++i) {
        string code = "";
        int c = i;           // 当前节点
        int p = HuffmanTree[i].parent; // 父节点
        
        while (p != 0) {
            if (HuffmanTree[p].lchild == c)
                code = "0" + code; // 左分支为 0
            else
                code = "1" + code; // 右分支为 1
            
            c = p;
            p = HuffmanTree[p].parent;
        }
        HuffmanCode[i] = code;
        cout << "字符: " << HuffmanTree[i].data << "  编码: " << code << endl;
    }
}

// 编码：将 ToBeTran 中的正文编码存入 CodeFile
void Encoding() {
    
    GenerateCodes();

    string text;
    cout << "请输入要编码的字符串 : ";
    cin >> text;

    ofstream outTran(FILE_TO_TRAN);
    outTran << text;
    outTran.close();

    // 开始编码
    ofstream outCode(FILE_CODE);
    string binaryStr = "";
    
    for (char c : text) {// 遍历text每个字符
        bool found = false;
        for (int i = 1; i <= n; ++i) {
            if (HuffmanTree[i].data == c) {
                outCode << HuffmanCode[i];
                binaryStr += HuffmanCode[i];// 拼接到结果字符串
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "字符 '" << c << "' 不在字符集中，请检查输入" << endl;
        }
    }
    outCode.close();
    cout << "编码完成，结果: " << binaryStr << endl;
}

//译码：读取 CodeFile 译码存入 TextFile
void Decoding() {
    ifstream inFile(FILE_CODE);
    if (!inFile) {
        cerr << "无法打开 " << FILE_CODE << endl;
        return;
    }
    string binaryStr;
    inFile >> binaryStr; // 读取 01 串
    inFile.close();

    string result = "";
    int root = 2 * n - 1; // 根节点下标
    int current = root;

    for (char bit : binaryStr) {
        if (bit == '0') current = HuffmanTree[current].lchild;
        else if (bit == '1') current = HuffmanTree[current].rchild;

        // 如果是叶子节点 
        if (HuffmanTree[current].lchild == 0 && HuffmanTree[current].rchild == 0) {
            result += HuffmanTree[current].data;
            current = root; // 复位回根节点，准备译下一个字
        }
    }

    cout << "译码结果: " << result << endl;
    
    ofstream outText(FILE_TEXT);
    outText << result;
    outText.close();
}

// 校验：比较两个文件是否一致
void Verification() {
    ifstream f1(FILE_TO_TRAN), f2(FILE_TEXT);

    string s1, s2;
    f1 >> s1;
    f2 >> s2;
    
    if (s1 == s2) {
        cout << "校验成功，原文与译码文件一致。" << endl;
    } else {
        cout << "校验失败，内容不一致。" << endl;
    }
    f1.close(); f2.close();
}

// 打印哈夫曼树结构
void PrintTree() {
    cout << "\n下标\t字符\t权值\t父节点\t左孩\t右孩" << endl;
    for (int i = 1; i <= 2 * n - 1; ++i) {
        cout << i << "\t" 
             << (HuffmanTree[i].data == '\0' ? '-' : HuffmanTree[i].data) << "\t"
             << HuffmanTree[i].weight << "\t"
             << HuffmanTree[i].parent << "\t"
             << HuffmanTree[i].lchild << "\t"
             << HuffmanTree[i].rchild << endl;
    }
}

int main() {
    char command;
    while (true) {
        cout << "\n=哈夫曼编码/译码系统" << endl;
        cout << "I: 初始化 (Initialization)" << endl;
        cout << "E: 编码 (Encoding)" << endl;
        cout << "D: 译码 (Decoding)" << endl;
        cout << "P: 打印 (Print)" << endl;
        cout << "V: 校验 (Verification)" << endl;
        cout << "Q: 退出 (Quit)" << endl;
        cout << "请输入指令: ";
        cin >> command;

        switch (toupper(command)) {
            case 'I': Initialization(); break;
            case 'E': Encoding(); break;
            case 'D': Decoding(); break;
            case 'P': PrintTree(); break;
            case 'V': Verification(); break;
            case 'Q': cout << "退出系统。" << endl; return 0;
            default: cout << "无效指令，请重试。" << endl;
        }
    }
    return 0;
}
/*
a 0.05 b 0.29 c 0.07 d 0.08 e 0.14 f 0.23 g 0.03 h 0.11
bbfehagd
101001110001000100001111
*/