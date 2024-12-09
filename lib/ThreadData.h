#pragma once
#include <string>
#include "Playing.h"

enum ResultParse {Exit, Correct, Failed};

class CommandParser {
public:
    std::pair<std::string, ResultParse> ParseCommand(std::string cmd, Game& game);
};