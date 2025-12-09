#include <iostream>
#include <iomanip>
#include "../include/lexer.hpp"

// 宏定义测试开关 
#ifdef TEST_LEXER

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: lexer_test.exe <source_file>" << std::endl;
        return 1;
    }

    Lexer lexer;
    if (!lexer.initScanner(argv[1])) {
        std::cout << "Failed to open file: " << argv[1] << std::endl;
        return 1;
    }

    std::cout << "Token Type    Lexeme        Value       FuncPtr" << std::endl;
    std::cout << "------------------------------------------------" << std::endl;

    Token token;
    while (true) {
        token = lexer.getToken();
        if (token.type == NONTOKEN) break;

        std::cout << std::setw(10) << token.type 
                  << std::setw(14) << token.lexeme 
                  << std::setw(12) << token.value 
                  << std::setw(12) << (void*)token.FuncPtr << std::endl;
        
        if (token.type == ERRTOKEN) {
            std::cout << "Error on line " << token.lineNo << std::endl;
        }
    }

    lexer.closeScanner();
    return 0;
}
#endif