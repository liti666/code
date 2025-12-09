//括号匹配
 #include <iostream>
 #include <cstring>
 using namespace std;

 const int MAX_SIZE = 100;  // 栈的最大容量

 typedef struct
 {
 char data[MAX_SIZE];
    int top;
 }stack;
 void initStack(stack &s) {
        s.top = -1;
    }
 void push(stack&s,char value) {
        if (s.top==MAX_SIZE-1) {
            return;
        }
        s.data[++s.top] = value;
    }
char pop(stack&s) {
        if (s.top==-1) {
            return '\0';
        }
        return s.data[s.top--];
    }
char getTop(stack&s) {
        if (s.top==-1) {
            return '\0';
        }
        return s.data[s.top];
    }
bool CheckBrackets(char *expr) {
    stack s;  
    initStack(s);
    // 遍历表达式
    for (int i = 0; expr[i] != '\0'; i++) {
        // 如果是左括号，则入栈
        if (expr[i] == '(' || expr[i] == '[' || expr[i] == '{') {
            push(s ,expr[i]);
        }
        // 如果是右括号，则判断匹配情况
        else if (expr[i] == ')' || expr[i] == ']' || expr[i] == '}') {
            // 遇到右括号时栈为空，即不存在与之匹配的左括号
            if (s.top==-1) {
                return false;
            } else {
                // 栈中有左括号，读取栈顶的左括号（不出栈）
                char c = getTop(s);
                
                // 检查括号是否匹配
                switch (expr[i]) {
                    case ')': 
                        if (c != '(') {
                            return false;  // 不匹配：当前括号是")"，栈顶不是"("
                        }
                        break;
                    case ']': 
                        if (c != '[') {
                            return false;  // 不匹配：当前括号是"]"，栈顶不是"["
                        }
                        break;
                    case '}': 
                        if (c != '{') {
                            return false;  // 不匹配：当前括号是"}"，栈顶不是"{"
                        }
                        break;
                }
                pop(s);  // 匹配成功，栈顶的左括号出栈
            }
        }
    }
    
    // 已到表达式末尾，如果栈为空则完全匹配
    if (s.top==-1) {
        return true;
    }
    
    // 表达式中的左括号多（留在栈中），右括号少，括号不完全匹配
    return false;
}
int main() {
    char expr[101];  // 存储表达式
    
    cout << "请输入表达式（输入空行结束）：" << endl;
    
    // 读取多个表达式，直到输入空行
    while (true) {
        cin.getline(expr, 101);
        
        // 如果输入空行，结束程序
        if (strlen(expr) == 0) {
            break;
        }
        
        // 检查括号匹配并输出结果
        if (CheckBrackets(expr)) {
            cout << "yes" << endl;
        } else {
            cout << "no" << endl;
        }
    }
    // 测试用例
    char test1[] = "[(d+f)*{}2]";
    char test2[] = "[(2+3))";
    char test3[] = "()}";
    char test4[] = "[4(6]7)9";
    
    cout << test1 << " : " << (CheckBrackets(test1) ? "yes" : "no") << endl;
    cout << test2 << " : " << (CheckBrackets(test2) ? "yes" : "no") << endl;
    cout << test3 << " : " << (CheckBrackets(test3) ? "yes" : "no") << endl;
    cout << test4 << " : " << (CheckBrackets(test4) ? "yes" : "no") << endl;
    
    return 0;
}
