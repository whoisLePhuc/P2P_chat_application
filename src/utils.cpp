#include "utils.h"
#include <sstream>
#include <iostream>

std::vector<std::string> utils::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        if (!token.empty()) tokens.push_back(token);
    }
    return tokens;
}

void utils::log(const std::string& msg) {
    std::cout << "[LOG] " << msg << std::endl;
}