#include <string>
#include <iostream>
#include <gtest/gtest.h>
#include <sstream>
#include "../lib/ThreadData.h"
#include "../lib/Playing.h"

int MyProgram(std::istream& in, std::ostream& out) {
    Game game;
        CommandParser parser;

        while (true) {
            std::string cmd;
            std::getline(in, cmd);

            auto result = parser.ParseCommand(cmd, game);

            out << result.first << std::endl;
            
            if (result.second == EnumGames::ResultCommand::Exit) {
                return EXIT_SUCCESS;
            }
        }

    return EXIT_SUCCESS;
}

std::string TextIn(const std::string& input) {
    return input + "\nexit";
}

std::string Expected(const std::string& expected) {
    return expected + "\nBye\n";
}

TEST(BattleShip, PingPong) {
    std::istringstream in(TextIn("ping"));
    std::ostringstream out;
    
    ASSERT_TRUE(!MyProgram(in, out));
    ASSERT_EQ(out.str(), Expected("pong"));
}

TEST(BattleShip, CreateSlave) {
    std::istringstream in(TextIn("create slave\n"
    "set height 10\nset width 10\nset count 1 1\nstart\nstop"));
    std::ostringstream out;
    
    ASSERT_TRUE(!MyProgram(in, out));
    ASSERT_EQ(out.str(), Expected("ok\nok\nok\nok\nok\nok"));
}

TEST(BattleShip, CreateMaster) {
    std::istringstream in(TextIn("create master\nget height\nget width"));
    std::ostringstream out;
    
    ASSERT_TRUE(!MyProgram(in, out));
}

TEST(BattleShip, FirstGame) {
    std::istringstream in(TextIn("load ../../tests/game_1.txt"
    "\nstart\nshot 0 0\nfinished\nlose\nwin"));
    std::ostringstream out;
    
    ASSERT_TRUE(!MyProgram(in, out));
    ASSERT_EQ(out.str(), Expected("ok\nok\nkill\nyes\nyes\nno"));
}

TEST(BattleShip, Winner) {
    std::istringstream in(TextIn("load ../../tests/game_1.txt"
    "\nstart\nshot\nset result kill\nfinished\nwin\nlose"));
    std::ostringstream out;
    
    ASSERT_TRUE(!MyProgram(in, out));
    ASSERT_EQ(out.str(), Expected("ok\nok\n3 0\nok\nyes\nyes\nno"));
}

TEST(BattleShip, FieldNotExist) {
    std::istringstream in(TextIn("create slave\nset count 4 1234\nset width 10\nset height 10\nstart"));
    std::ostringstream out;
    
    ASSERT_TRUE(!MyProgram(in, out));
    ASSERT_EQ(out.str(), Expected("ok\nok\nok\nfailed\nfailed"));
}