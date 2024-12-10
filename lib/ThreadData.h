#pragma once
#include <string>
#include "Playing.h"

class CommandParser {
public:
    std::pair<std::string, EnumGames::ResultCommand> ParseCommand(const std::string& cmd, Game& game);
};