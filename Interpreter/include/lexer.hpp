#include "token.hpp"
#include <fstream>
#include <vector>

class Lexer {
private:
    std::ifstream srcFile;
    int lineNum;
    char currentChar;
    
    // 辅助函数
    char getChar();
    void backChar(char c);
    void preProcess(); // 跳过空白和注释

public:
    Lexer();
    ~Lexer();
    
    bool initScanner(const char* fileName); // 初始化
    Token getToken(); // 获取下一个记号 [cite: 194]
    void closeScanner();
};