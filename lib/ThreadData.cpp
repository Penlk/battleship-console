#include "ThreadData.h"
#include <string>

std::pair<std::string, ResultParse> CommandParser::ParseCommand(std::string cmd, Game& game) {
    std::pair<std::string, ResultParse> result;

    if (cmd == "exit") {
        result = {"Bye", ResultParse::Exit};
    } else if (cmd == "ping") {
        result = {"pong", ResultParse::Correct};
    } else if (cmd == "create master") {
        game.MasterRules();
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "create slave") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "start") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "stop") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("set width ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "get width") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("set height ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "get height") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("set count ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("get count ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("set strategy ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("shot ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "shot") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("set result ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "finished") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "win") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd == "lose") {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("dump ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else if (cmd.find("load ") != std::string::npos) {
        result = {"ok", ResultParse::Correct};
    } else {
        result = {"What is this??????\nI just don't do anything", ResultParse::Failed};
    }

    return result;
}