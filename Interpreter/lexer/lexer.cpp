#include "../include/lexer.hpp"
#include <iostream>
#include <cctype>
#include <map>
#include <cmath>
#include <algorithm>

// 简单的辅助数学函数，用于扩展 _AYY_ 
double func_ayy(double x) { return std::sin(x) + std::cos(x); }

// 符号表结构
struct SymbolEntry {
    TokenType type;
    double value;
    double (*func)(double);
};

// 符号表初始化
static std::map<std::string, SymbolEntry> SymbolTable = {
    {"ORIGIN", {ORIGIN, 0, nullptr}},
    {"SCALE",  {SCALE, 0, nullptr}},
    {"ROT",    {ROT, 0, nullptr}},
    {"IS",     {IS, 0, nullptr}},
    {"TO",     {TO, 0, nullptr}},
    {"STEP",   {STEP, 0, nullptr}},
    {"DRAW",   {DRAW, 0, nullptr}},
    {"FOR",    {FOR, 0, nullptr}},
    {"FROM",   {FROM, 0, nullptr}},
    {"COLOR",  {COLOR, 0, nullptr}}, // 
    {"T",      {T, 0, nullptr}},
    
    // 常量
    {"PI",     {CONST_ID, 3.1415926535, nullptr}},
    {"E",      {CONST_ID, 2.718281828, nullptr}},
    {"XD",     {CONST_ID, 1.0, nullptr}}, //  扩展常量
    {"WXQ",    {CONST_ID, 2.0, nullptr}}, //  扩展常量

    // 函数
    {"SIN",    {FUNC, 0, std::sin}},
    {"COS",    {FUNC, 0, std::cos}},
    {"TAN",    {FUNC, 0, std::tan}},
    {"LOG",    {FUNC, 0, std::log}},
    {"EXP",    {FUNC, 0, std::exp}},
    {"SQRT",   {FUNC, 0, std::sqrt}},
    {"_AYY_",  {FUNC, 0, func_ayy}}      //  扩展函数
};

Lexer::Lexer() : lineNum(1), currentChar(' ') {}
Lexer::~Lexer() { closeScanner(); }

bool Lexer::initScanner(const char* fileName) {
    srcFile.open(fileName);
    return srcFile.is_open();
}

void Lexer::closeScanner() {
    if (srcFile.is_open()) srcFile.close();
}

char Lexer::getChar() {
    char c = srcFile.get();
    if (c == '\n') lineNum++;
    return c;
}

void Lexer::backChar(char c) {
    if (c == '\n') lineNum--;
    srcFile.putback(c);
}

// 核心：获取 Token
Token Lexer::getToken() {
    Token token;
    
    // 1. 跳过空白和注释 (-- 或 //)
    while (true) {
        while (isspace(currentChar)) currentChar = getChar();
        
        if (currentChar == EOF) {
            token.type = NONTOKEN;
            return token;
        }

        // 处理注释
        if (currentChar == '-' || currentChar == '/') {
            char next = getChar();
            if ((currentChar == '-' && next == '-') || (currentChar == '/' && next == '/')) {
                while (currentChar != '\n' && currentChar != EOF) currentChar = getChar();
                continue; // 注释行跳过，继续循环
            } else {
                backChar(next); // 不是注释，回退
            }
        }
        break; // 找到有效字符
    }

    token.lineNo = lineNum;

    // 2. 识别 ID (关键字、函数、参数、常量)
    if (isalpha(currentChar) || currentChar == '_') { // _ 用于 _AYY_
        std::string buffer;
        while (isalnum(currentChar) || currentChar == '_') {
            buffer += toupper(currentChar); // 不区分大小写
            currentChar = getChar();
        }
        backChar(currentChar); // 多读了一个，回退
        currentChar = ' ';     // 重置

        token.lexeme = buffer; // [cite: 191] 直接存储文本
        
        // 查表
        auto it = SymbolTable.find(buffer);
        if (it != SymbolTable.end()) {
            token.type = it->second.type;
            token.value = it->second.value;
            token.FuncPtr = it->second.func;
        } else {
            token.type = ERRTOKEN; // 这是一个严格的解释器，未知 ID 视为错误 [cite: 194]
        }
        return token;
    }

    // 3. 识别数字 (CONST_ID)
    if (isdigit(currentChar)) {
        std::string buffer;
        while (isdigit(currentChar) || currentChar == '.') {
            buffer += currentChar;
            currentChar = getChar();
        }
        backChar(currentChar);
        currentChar = ' ';

        token.type = CONST_ID;
        token.lexeme = buffer;
        token.value = std::stod(buffer);
        return token;
    }

    // 4. 识别运算符和分隔符
    switch (currentChar) {
        case ';': token.type = SEMICO; break;
        case '(': token.type = L_BRACKET; break;
        case ')': token.type = R_BRACKET; break;
        case ',': token.type = COMMA; break;
        case '+': token.type = PLUS; break;
        case '-': token.type = MINUS; break; // 注意：前面已经处理过注释的情况
        case '/': token.type = DIV; break;
        case '*': 
            {
                char next = getChar();
                if (next == '*') token.type = POWER;
                else { backChar(next); token.type = MUL; }
            }
            break;
        default: token.type = ERRTOKEN; break;
    }
    
    token.lexeme += currentChar; // 对于单字符 Token
    currentChar = getChar(); // 预读下一个
    return token;
}