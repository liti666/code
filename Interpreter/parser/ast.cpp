#include "../include/ast.hpp"
#include <cmath>
#include <iostream>
#include <string>

// --- 全局变量定义 ---
double t_value = 0.0;
double* Expr_T::currentT = &t_value; // 定义 Expr_T 的静态成员

// 全局绘图参数
double Origin_x = 0, Origin_y = 0;
double Scale_x = 1, Scale_y = 1;
double Rot_ang = 0;

// --- AST 方法实现 ---

// Expr_Binary 实现
double Expr_Binary::eval() {
    double l = left->eval();
    double r = right->eval();
    switch(op) {
        case PLUS: return l + r;
        case MINUS: return l - r;
        case MUL: return l * r;
        case DIV: return l / r; 
        case POWER: return std::pow(l, r);
        default: return 0;
    }
}

void Expr_Binary::print(int indent) {
    for(int i=0; i<indent; ++i) std::cout << "  ";
    std::string opStr;
    switch(op) {
        case PLUS: opStr = "+"; break;
        case MINUS: opStr = "-"; break;
        case MUL: opStr = "*"; break;
        case DIV: opStr = "/"; break;
        case POWER: opStr = "**"; break;
        default: opStr = "?"; break;
    }
    std::cout << "BinaryOp: " << opStr << std::endl;
    left->print(indent+1);
    right->print(indent+1);
}

// Expr_Func 实现 (print)
void Expr_Func::print(int indent) {
    for(int i=0; i<indent; ++i) std::cout << "  ";
    std::cout << "Function Call" << std::endl;
    child->print(indent+1);
}

// Stmt_Origin 实现
double Stmt_Origin::eval() {
    Origin_x = x_expr->eval();
    Origin_y = y_expr->eval();
    std::cout << "Action: Set Origin to (" << Origin_x << ", " << Origin_y << ")" << std::endl;
    return 0;
}
void Stmt_Origin::print(int indent) {
    for(int i=0; i<indent; ++i) std::cout << "  ";
    std::cout << "Statement: Origin" << std::endl;
    x_expr->print(indent+1);
    y_expr->print(indent+1);
}

// Stmt_Scale 实现
double Stmt_Scale::eval() {
    Scale_x = x_expr->eval();
    Scale_y = y_expr->eval();
    std::cout << "Action: Set Scale to (" << Scale_x << ", " << Scale_y << ")" << std::endl;
    return 0;
}
void Stmt_Scale::print(int indent) {
    for(int i=0; i<indent; ++i) std::cout << "  ";
    std::cout << "Statement: Scale" << std::endl;
    x_expr->print(indent+1);
    y_expr->print(indent+1);
}

// Stmt_Rot 实现
double Stmt_Rot::eval() {
    Rot_ang = angle_expr->eval();
    std::cout << "Action: Set Rotation to " << Rot_ang << " rad" << std::endl;
    return 0;
}
void Stmt_Rot::print(int indent) {
    for(int i=0; i<indent; ++i) std::cout << "  ";
    std::cout << "Statement: Rotate" << std::endl;
    angle_expr->print(indent+1);
}

// Stmt_For 实现
double Stmt_For::eval() {
    double s = start->eval();
    double e = end->eval();
    double st = step->eval();
    
    std::cout << "Action: Start Drawing Loop (T from " << s << " to " << e << " step " << st << ")" << std::endl;
    
    for(double t = s; t <= e; t += st) {
        *Expr_T::currentT = t; 
        
        double x = x_expr->eval();
        double y = y_expr->eval();
        
        // 坐标变换
        x *= Scale_x;
        y *= Scale_y;
        
        double temp_x = x * std::cos(Rot_ang) + y * std::sin(Rot_ang);
        y = y * std::cos(Rot_ang) - x * std::sin(Rot_ang);
        x = temp_x;
        
        x += Origin_x;
        y += Origin_y;
        
        std::cout << "Draw Point: (" << x << ", " << y << ")" << std::endl;
    }
    return 0;
}

void Stmt_For::print(int indent) {
    for(int i=0; i<indent; ++i) std::cout << "  ";
    std::cout << "Statement: For-Loop" << std::endl;
    start->print(indent+1);
    end->print(indent+1);
    step->print(indent+1);
}