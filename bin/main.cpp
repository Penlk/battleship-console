#include "main.h"

int main() {
    Game game;
    CommandParser parser;

    while (true) {
        std::string cmd;
        std::getline(std::cin, cmd);

        auto result = parser.ParseCommand(cmd, game);

        std::cout << result.first << std::endl;
        
        if (result.second == EnumGames::ResultCommand::Exit) {
            return EXIT_SUCCESS;
        }
    }

    return EXIT_SUCCESS;
}