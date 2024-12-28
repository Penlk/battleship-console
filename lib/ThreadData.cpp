#include <string>
#include <vector>
#include <sstream>
#include "ThreadData.h"

std::string BoolToString(bool per) {
    return per ? "yes" : "no";
};

std::string GetWord(const std::vector<std::string>& words, int index) {
    if (words.size() <= index) {
        return "0";
    }

    return words[index];
}

std::pair<std::string, EnumGames::ResultCommand> 
CommandParser::ParseCommand(const std::string& cmd, Game& game) {
    
    std::pair<std::string, EnumGames::ResultCommand> result = 
    {"failed", EnumGames::ResultCommand::Failed};

    std::vector<std::string> words = SplitString(cmd);

    if (cmd == "exit") result = {"Bye", EnumGames::ResultCommand::Exit};
    else if (cmd == "ping") result = {"pong", EnumGames::ResultCommand::Correct};
    else if (cmd == "create master") result = {"ok", game.SetRole(Game::Roles::Master)};
    else if (cmd == "create slave") result = {"ok", game.SetRole(Game::Roles::Slave)};
    else if (cmd == "start") result = {"ok", game.Start()};
    else if (cmd == "stop") result = {"ok", game.Stop()};
    else if (cmd == "get width") result = {std::to_string(game.GetWidth()), EnumGames::ResultCommand::Correct};
    else if (cmd == "get height") result = {std::to_string(game.GetHeight()), EnumGames::ResultCommand::Correct};
    else if (cmd == "finished") result = {BoolToString(game.IsFinished()), EnumGames::ResultCommand::Correct};
    else if (cmd == "win") result = {BoolToString(game.IsWin()), EnumGames::ResultCommand::Correct};
    else if (cmd == "lose") result = {BoolToString(game.IsLose()), EnumGames::ResultCommand::Correct};
    else if (cmd.find("set width ") == 0) result = {"ok", game.SetWidth(std::stoull(GetWord(words, 2)))};
    else if (cmd.find("set height ") == 0) result = {"ok", game.SetHeight(std::stoull(GetWord(words, 2)))};
    else if (cmd.find("dump ") == 0) result = {"ok", game.Dump(GetWord(words, 1))};
    else if (cmd.find("load ") == 0) result = {"ok", game.Load(GetWord(words, 1))};
    else if (cmd == "shot") result = {PairToString(game.Shooting()), EnumGames::ResultCommand::Correct};

    else if (cmd.find("set count ") == 0) {
        uint64_t param1 = std::stoull(GetWord(words, 2));
        uint32_t param2 = std::stoul(GetWord(words, 3));
        result = {"ok", game.SetCount(param1, param2)};
    }

    else if (cmd.find("set strategy ") == 0) {
        std::string strategy = GetWord(words, 2);
        if (strategy == "ordered") {
            game.SetStrategy(EnumGames::NameStrategies::Ordered);
        } else if (strategy == "custom") {
            game.SetStrategy(EnumGames::NameStrategies::Custom);
        }
        result = {"ok", EnumGames::ResultCommand::Correct};
    }

    else if (cmd.find("shot ") == 0) {
        uint64_t x = std::stoull(GetWord(words, 1));
        uint64_t y = std::stoull(GetWord(words, 2));
        result = {ConvertTypeShotToString(game.Raked({x, y})), EnumGames::ResultCommand::Correct};
    }

    else if (cmd.find("set result ") == 0) {
        EnumGames::TypeShot shot = EnumGames::ConvertStringToTypeShot(GetWord(words, 2));
        game.SetResultShoot(shot);
        result = {"ok", EnumGames::ResultCommand::Correct};
    }

    if (result.second == EnumGames::ResultCommand::Failed) {
        result.first = "failed";
    }

    return result;
}