#pragma once
#include "token.hpp"
#include <vector>
#include <iostream>
#include <string>
#include <cmath>

// --- AST 基类 ---
class AST {
public:
    virtual ~AST() {}
    virtual double eval() = 0; 
    virtual void print(int indent = 0) = 0;
};

class AST_Expression : public AST {};
class AST_Statement : public AST {};

// --- 表达式节点 ---

// 常数节点 (内联实现)
class Expr_Const : public AST_Expression {
    double value;
public:
    Expr_Const(double v) : value(v) {}
    double eval() override { return value; }
    void print(int indent) override {
        for(int i=0; i<indent; ++i) std::cout << "  ";
        std::cout << "Const: " << value << std::endl;
    }
};

// 参数 T 节点 (内联实现 eval/print，但静态变量在 cpp 定义)
class Expr_T : public AST_Expression {
public:
    static double* currentT; 
    double eval() override { return *currentT; }
    void print(int indent) override {
        for(int i=0; i<indent; ++i) std::cout << "  ";
        std::cout << "Parameter: T" << std::endl;
    }
};

// 二元运算节点 (在 cpp 实现)
class Expr_Binary : public AST_Expression {
    TokenType op;
    AST_Expression *left, *right;
public:
    Expr_Binary(TokenType op, AST_Expression* l, AST_Expression* r) 
        : op(op), left(l), right(r) {}
    ~Expr_Binary() { delete left; delete right; }
    
    double eval() override;      // 实现在 ast.cpp
    void print(int indent) override; // 实现在 ast.cpp
};

// 函数调用节点 (eval 内联，print 在 cpp 实现)
class Expr_Func : public AST_Expression {
    double (*funcPtr)(double);
    AST_Expression* child;
public:
    Expr_Func(double (*fp)(double), AST_Expression* c) 
        : funcPtr(fp), child(c) {}
    ~Expr_Func() { delete child; }
    
    double eval() override { return funcPtr(child->eval()); }
    void print(int indent) override; // 实现在 ast.cpp
};

// --- 语句节点 ---

// Origin 语句 (在 cpp 实现)
class Stmt_Origin : public AST_Statement {
public:
    AST_Expression *x_expr, *y_expr;
    Stmt_Origin(AST_Expression* x, AST_Expression* y) : x_expr(x), y_expr(y) {}
    double eval() override;
    void print(int indent) override;
};

// Scale 语句 (在 cpp 实现)
class Stmt_Scale : public AST_Statement {
public:
    AST_Expression *x_expr, *y_expr;
    Stmt_Scale(AST_Expression* x, AST_Expression* y) : x_expr(x), y_expr(y) {}
    double eval() override;
    void print(int indent) override;
};

// Rot 语句 (在 cpp 实现)
class Stmt_Rot : public AST_Statement {
public:
    AST_Expression *angle_expr;
    Stmt_Rot(AST_Expression* a) : angle_expr(a) {}
    double eval() override;
    void print(int indent) override;
};

// Color 语句 (完全内联实现，不需要 cpp)
class Stmt_Color : public AST_Statement {
public:
    AST_Expression *r_expr, *g_expr, *b_expr;
    std::string colorName;
    bool isName; 

    Stmt_Color(AST_Expression* r, AST_Expression* g, AST_Expression* b) 
        : r_expr(r), g_expr(g), b_expr(b), isName(false) {}
    
    Stmt_Color(std::string name) 
        : r_expr(nullptr), g_expr(nullptr), b_expr(nullptr), colorName(name), isName(true) {}
    
    double eval() override {
        if(isName) std::cout << "Action: Set Color to " << colorName << std::endl;
        else std::cout << "Action: Set Color RGB (Expr)" << std::endl;
        return 0;
    }
    
    void print(int indent) override {
        for(int i=0; i<indent; ++i) std::cout << "  ";
        std::cout << "Statement: Color" << std::endl;
    }
};

// For 语句 (在 cpp 实现)
class Stmt_For : public AST_Statement {
public:
    AST_Expression *start, *end, *step;
    AST_Expression *x_expr, *y_expr;
    Stmt_For(AST_Expression* s, AST_Expression* e, AST_Expression* st, 
             AST_Expression* x, AST_Expression* y)
        : start(s), end(e), step(st), x_expr(x), y_expr(y) {}
    double eval() override;
    void print(int indent) override;
};

// Program 节点 (内联实现)
class Program : public AST {
public:
    std::vector<AST_Statement*> statements;
    ~Program() { for(auto s : statements) delete s; }
    double eval() override {
        for(auto s : statements) s->eval();
        return 0;
    }
    void print(int indent) override {
        std::cout << "Program Start:" << std::endl;
        for(auto s : statements) s->print(indent + 1);
    }
};