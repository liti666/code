#pragma once
#include <iostream>
#include <string>
class ErrLog {
public:
    static void ReportError(int line, const std::string& msg) {
        std::cerr << "Error [Line " << line << "]: " << msg << std::endl;
    }
};