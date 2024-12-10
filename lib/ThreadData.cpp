#include <string>
#include <vector>
#include <sstream>
#include "ThreadData.h"

std::vector<std::string> SplitString(const std::string& str) {
    std::istringstream iss(str);

    return {std::istream_iterator<std::string>(iss), std::istream_iterator<std::string>()};
}

std::string PairToString(const std::pair<uint64_t, uint64_t>& pair) {
    return std::to_string(pair.first) + " " + std::to_string(pair.second);
}

std::string BoolToString(bool per) {
    return per ? "yes" : "no";
};

std::pair<std::string, ResultCommand> CommandParser::ParseCommand(std::string cmd, Game& game) {
    std::pair<std::string, ResultCommand> result;

    std::vector<std::string> words = SplitString(cmd);

    if (cmd == "exit") {
        result = {"Bye", ResultCommand::Exit};
    } else if (cmd == "ping") {
        result = {"pong", ResultCommand::Correct};
    } else if (cmd == "create master") {
        game.SetRole(Game::Roles::Master);
        result = {"ok", ResultCommand::Correct};
    } else if (cmd == "create slave") {
        game.SetRole(Game::Roles::Slave);
        result = {"ok", ResultCommand::Correct};
    } else if (cmd == "start") {
        game.Start();
        result = {"ok", ResultCommand::Correct};
    } else if (cmd == "stop") {
        game.Stop();
        result = {"ok", ResultCommand::Correct};
    } else if (cmd.find("set width ") != std::string::npos) {
        game.SetWidth(std::stoul(words[2]));
        result = {"ok", ResultCommand::Correct};
    } else if (cmd == "get width") {
        result = {PairToString(game.GetWidth()), ResultCommand::Correct};
    } else if (cmd.find("set height ") != std::string::npos) {
        game.SetHeight(std::stoul(words[2]));
        result = {"ok", ResultCommand::Correct};
    } else if (cmd == "get height") {
        result = {PairToString(game.GetHeight()), ResultCommand::Correct};
    } else if (cmd.find("set count ") != std::string::npos) {
        game.SetCount(std::stoul(words[2]), std::stoul(words[3]));
        result = {"ok", ResultCommand::Correct};
    } else if (cmd.find("get count ") != std::string::npos) {
        result = {std::to_string(game.GetCount(std::stoul(words[2]))), ResultCommand::Correct};
    } else if (cmd.find("set strategy ") != std::string::npos) {
        if (words[2] == "ordered") {
            game.SetStrategy(Strategy::NameStrategies::Ordered);
        } else if (words[2] == "custom") {
            game.SetStrategy(Strategy::NameStrategies::Custom);
        }
        else {

        }

        result = {"ok", ResultCommand::Correct};
    } else if (cmd.find("shot ") != std::string::npos) {
        std::pair<uint64_t, uint64_t> coord = {std::stoul(words[1]), std::stoul(words[2])};
        result = {game.ConvertTypeShotToString(game.Raked(coord)), ResultCommand::Correct};
    } else if (cmd == "shot") {
        result = {PairToString(game.Shooting()), ResultCommand::Correct};
    } else if (cmd.find("set result ") != std::string::npos) {
        game.SetResultShoot(game.ConvertStringToTypeShot(words[2]));
        result = {"ok", ResultCommand::Correct};
    } else if (cmd == "finished") {
        result = {BoolToString(game.IsFinished()), ResultCommand::Correct};
    } else if (cmd == "win") {
        result = {BoolToString(game.IsWin()), ResultCommand::Correct};
    } else if (cmd == "lose") {
        result = {BoolToString(game.IsLose()), ResultCommand::Correct};
    } else if (cmd.find("dump ") != std::string::npos) {
        game.Dump(words[1]);
        result = {"ok", ResultCommand::Correct};
    } else if (cmd.find("load ") != std::string::npos) {
        game.Load(words[1]);
        result = {"ok", ResultCommand::Correct};
    } else {
        result = {"What is this??????\nI just don't do anything", ResultCommand::Failed};
    }

    return result;
}