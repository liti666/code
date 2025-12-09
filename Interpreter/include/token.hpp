#pragma once
#include <string>

enum TokenType {
    // 关键字
    ORIGIN, SCALE, ROT, IS, TO, STEP, DRAW, FOR, FROM, 
    COLOR, //  扩展：颜色设置
    
    // 预定义常量与函数
    T,          // 参数 T
    FUNC,       // 函数 (SIN, COS, _AYY_ 等)
    CONST_ID,   // 常数 (PI, E, XD, WXQ 等) 

    // 运算符
    PLUS, MINUS, MUL, DIV, POWER, // +, -, *, /, **

    // 分隔符
    SEMICO, L_BRACKET, R_BRACKET, COMMA, // ;, (, ), ,

    // 辅助
    NONTOKEN,   // 结束
    ERRTOKEN,   // 错误 [cite: 194]
    ID          // 标识符（用于查符号表）
};

// 记号类 [cite: 191]
struct Token {
    TokenType type;
    std::string lexeme; // 原始文本 [cite: 191]
    double value;       // 常数值
    double (*FuncPtr)(double); // 函数指针
    int lineNo;         // 行号，用于错误报告
    
    Token() : type(NONTOKEN), value(0), FuncPtr(nullptr), lineNo(0) {}
};