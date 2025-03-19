#include "Enums.h"

std::string EnumGames::ConvertTypeShotToString(EnumGames::TypeShot shot) {
    switch (shot) {
    case EnumGames::TypeShot::Miss:
        return "miss";
        break;
    case EnumGames::TypeShot::Hit:
        return "hit";
        break;
    case EnumGames::TypeShot::Kill:
        return "kill";
        break;
    default:
        assert(0 && "Add more cases");
        break;
    }
}

EnumGames::TypeShot EnumGames::ConvertStringToTypeShot(const std::string& shot) {
    if (shot == "miss") {
        return EnumGames::TypeShot::Miss;
    } else if (shot == "hit") {
        return EnumGames::TypeShot::Hit;
    } else if (shot == "kill") {
        return EnumGames::TypeShot::Kill;
    } else {
        assert(0 && "NotInTypeShot");
    }

    return EnumGames::TypeShot::Miss;
}

std::string EnumGames::ConvertResultCommandToString(EnumGames::ResultCommand command) {
    if (command == EnumGames::ResultCommand::Correct) {
        return "ok";
    } else if (command == EnumGames::ResultCommand::Failed) {
        return "failed";
    } else if (command == EnumGames::ResultCommand::Exit) {
        return "bye bye :3";
    } else {
        assert(0 && "Add more cases");
    }

    return "What";
}
