#include "include/parser.hpp"
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string line;
    std::vector<std::string> tokens;
    while (std::getline(std::cin, line)) {
        if (!parser::tokenize(line, tokens)) {
            std::cout << "Invalid\n";
            continue;
        }
        if (tokens.empty()) continue; // 空格或空行合法且无输出
        // 根据 tokens[0] 分发指令
        if (tokens[0] == "exit" || tokens[0] == "quit") {
            // 退出
            if (tokens.size() == 1) break;
            std::cout << "Invalid\n";
            continue;
        }
        if (tokens[0] == "su") {
            // su [UserID] ([Password])? 
        }
        if (tokens[0] == "logout") {
            if (tokens.size() != 1) {
                std::cout << "Invalid\n";
                continue;
            } else {
                
            }
        }
    }
    return 0;
}