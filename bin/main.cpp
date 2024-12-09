#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include "../lib/ThreadData.h"
#include "../lib/Playing.h"

std::vector<std::string> SplitString(const std::string& str) {
    std::istringstream iss(str);

    return {std::istream_iterator<std::string>(iss), std::istream_iterator<std::string>()};
}

int main() {
    Role role;
    Game game;
    CommandParser parser;

    while (true) {
        std::string cmd;
        std::getline(std::cin, cmd);

        auto result = parser.ParseCommand(cmd, game);

        std::cout << result.first;
        
        if (result.second == ResultParse::Exit) {
            return 0;
        }

        std::vector<std::string> words = SplitString(cmd);
    }

    return 0;
}