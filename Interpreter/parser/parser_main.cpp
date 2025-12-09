#include "../include/lexer.hpp"
#include "../include/parser.hpp"
#include <iostream>

// --- 删除 #ifdef TEST_PARSER --- 

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: parser_test.exe <source_file>" << std::endl;
        return 1;
    }

    // 1. 初始化词法分析器
    Lexer lexer;
    if (!lexer.initScanner(argv[1])) {
        std::cout << "Failed to open file: " << argv[1] << std::endl;
        return 1;
    }

    std::cout << "Start Parsing..." << std::endl;

    // 2. 创建语法分析器并解析
    Parser parser(lexer);
    Program* root = parser.parse();

    // 3. 检查结果
    if (root) {
        std::cout << "\n[Success] AST Generated. Printing Tree Structure:\n" << std::endl;
        root->print(0); // 打印 AST 结构
        
        std::cout << "\n----------------------------------------" << std::endl;
        std::cout << "[Running] Executing Semantics (Pseudo-Draw):" << std::endl;
        std::cout << "----------------------------------------\n" << std::endl;
        
        root->eval();  // 执行语义动作（计算并打印点）
        
        delete root;
    } else {
        std::cout << "Parsing Failed (Empty AST)." << std::endl;
    }

    lexer.closeScanner();
    return 0;
}

// --- 删除 #endif ---