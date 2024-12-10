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

std::pair<std::string, EnumGames::ResultCommand> CommandParser::ParseCommand(std::string cmd, Game& game) {
    std::pair<std::string, EnumGames::ResultCommand> result = {"failed", EnumGames::ResultCommand::Failed};

    std::vector<std::string> words = SplitString(cmd);

    if (cmd == "exit") {
        result = {"Bye", EnumGames::ResultCommand::Exit};
    } else if (cmd == "ping") {
        result = {"pong", EnumGames::ResultCommand::Correct};
    } else if (cmd == "create master") {
        result = {"ok", game.SetRole(Game::Roles::Master)};
    } else if (cmd == "create slave") {
        result = {"ok", game.SetRole(Game::Roles::Slave)};
    } else if (cmd == "start") {
        result = {"ok", game.Start()};
    } else if (cmd == "stop") {
        result = {"ok", game.Stop()};
    } else if (cmd.find("set width ") != std::string::npos) {
        result = {"ok", game.SetWidth(std::stoull(GetWord(words, 2)))};
    } else if (cmd == "get width") {
        result = {std::to_string(game.GetWidth()), EnumGames::ResultCommand::Correct};
    } else if (cmd.find("set height ") != std::string::npos) {
        result = {"ok", game.SetHeight(std::stoull(GetWord(words, 2)))};
    } else if (cmd == "get height") {
        result = {std::to_string(game.GetHeight()), EnumGames::ResultCommand::Correct};
    } else if (cmd.find("set count ") != std::string::npos) {
        result = {"ok", game.SetCount(std::stoull(GetWord(words, 2)), std::stoul(words[3]))};
    } else if (cmd.find("get count ") != std::string::npos) {
        result = {std::to_string(game.GetCount(std::stoull(GetWord(words, 2)))), EnumGames::ResultCommand::Correct};
    } else if (cmd.find("set strategy ") != std::string::npos) {
        if (GetWord(words, 2) == "ordered") {
            game.SetStrategy(EnumGames::NameStrategies::Ordered);
        } else if (GetWord(words, 2) == "custom") {
            game.SetStrategy(EnumGames::NameStrategies::Custom);
        }
        else {
            //Something
        }

        result = {"ok", EnumGames::ResultCommand::Correct};
    } else if (cmd.find("shot ") != std::string::npos) {
        std::pair<uint64_t, uint64_t> coord = {std::stoull(GetWord(words, 1)), std::stoull(GetWord(words, 2))};
        result = {ConvertTypeShotToString(game.Raked(coord)), EnumGames::ResultCommand::Correct};
    } else if (cmd == "shot") {
        result = {PairToString(game.Shooting()), EnumGames::ResultCommand::Correct};
    } else if (cmd.find("set result ") != std::string::npos) {
        game.SetResultShoot(EnumGames::ConvertStringToTypeShot(GetWord(words, 2)));
        result = {"ok", EnumGames::ResultCommand::Correct};
    } else if (cmd == "finished") {
        result = {BoolToString(game.IsFinished()), EnumGames::ResultCommand::Correct};
    } else if (cmd == "win") {
        result = {BoolToString(game.IsWin()), EnumGames::ResultCommand::Correct};
    } else if (cmd == "lose") {
        result = {BoolToString(game.IsLose()), EnumGames::ResultCommand::Correct};
    } else if (cmd.find("dump ") != std::string::npos) {
        result = {"ok", game.Dump(GetWord(words, 1))};
    } else if (cmd.find("load ") != std::string::npos) {
        result = {"ok", game.Load(GetWord(words, 1))};
    } else {
        return {"What is this??????\nI just don't do anything", EnumGames::ResultCommand::Failed};
    }

    if (result.second == EnumGames::ResultCommand::Failed) {
        result.first = "failed";
    }

    return result;
}