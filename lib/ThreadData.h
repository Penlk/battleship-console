#pragma once
#include <string>
#include "Playing.h"

class CommandParser {
public:
    std::pair<std::string, EnumGames::ResultCommand> ParseCommand(std::string cmd, Game& game);
};