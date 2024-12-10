#include <cassert>
#include <cinttypes>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "Playing.h"

EnumGames::ResultCommand Game::SetRole(Roles role) {
    MyRole = role;
    if (role == Roles::Master) {
        usingStrategy->MasterRules(rules);
    }

    return EnumGames::ResultCommand::Correct;
}

EnumGames::ResultCommand Game::Start() {
    bool flag = false;

    for (uint16_t i = 0; i < Ship::maximumSizeShip; ++i) {
        if (rules.counterShip[i]) {
            flag = true;
        }
    }

    if (isStart || !flag) {
        return EnumGames::ResultCommand::Failed;
    }

    if (!isFill) {
        myField.SetWidth(rules.width);
        myField.SetHeight(rules.height);
        for (uint8_t size = Ship::maximumSizeShip; size > 0; --size) {
            myField.SetCountShip(size, rules.counterShip[size - 1]);
        }

        enemyField.SetWidth(rules.width);
        enemyField.SetHeight(rules.height);
        for (uint8_t size = Ship::maximumSizeShip; size > 0; --size) {
            enemyField.SetCountShip(size, rules.counterShip[size - 1]);
        }
        enemyField.SetRakedCells();

        usingStrategy->PlacementShips(myField);

        isFill = true;
    }

    isStart = true;

    return EnumGames::ResultCommand::Correct;
}

EnumGames::ResultCommand Game::Stop() {
    isStart = false;
    isFill = false;
    myField.ClearData();
    return EnumGames::ResultCommand::Correct;
}

EnumGames::ResultCommand Game::SetWidth(uint64_t width) {
    if (MyRole != Roles::Slave || width <= 0 || isStart) {
        return EnumGames::ResultCommand::Failed;
    }

    rules.width = width;

    if (rules.height > 0 && !IsCorrectField()) {
        return EnumGames::ResultCommand::Failed;
    }

    return EnumGames::ResultCommand::Correct;
}

EnumGames::ResultCommand Game::SetHeight(uint64_t height) {
    if (MyRole != Roles::Slave || height <= 0 || isStart) {
        return EnumGames::ResultCommand::Failed;
    }

    rules.height = height;

    if (rules.width > 0 && !IsCorrectField()) {
        return EnumGames::ResultCommand::Failed;
    }
    
    return EnumGames::ResultCommand::Correct;
}

EnumGames::ResultCommand Game::SetCount(int8_t sizeShip, uint64_t count) {
    if (MyRole != Roles::Slave || count <= 0 || isStart) {
        return EnumGames::ResultCommand::Failed;
    }
    

    rules.counterShip[sizeShip - 1] = count;
    
    if (rules.width > 0 && rules.height > 0 && !IsCorrectField()) {
        return EnumGames::ResultCommand::Failed;
    }

    return EnumGames::ResultCommand::Correct;
}

uint64_t Game::GetWidth() {
    return rules.width;
}

uint64_t Game::GetHeight() {
    return rules.height;
}

uint64_t Game::GetCount(int8_t sizeShip) {
    return rules.counterShip[sizeShip - 1];
}

EnumGames::ResultCommand Game::SetStrategy(EnumGames::NameStrategies name) {
    if (name == EnumGames::NameStrategies::Ordered) {
        if (usingStrategy) {
            delete usingStrategy;
        }
        usingStrategy = new StrategyOrder();
        return EnumGames::ResultCommand::Correct;
    } else if (name == EnumGames::NameStrategies::Custom) {
        if (usingStrategy) {
            delete usingStrategy;
        }
        usingStrategy = new StrategyNo1();
        return EnumGames::ResultCommand::Correct;
    } else {
        return EnumGames::ResultCommand::Failed;
    }

    return EnumGames::ResultCommand::Failed;
}

EnumGames::TypeShot Game::Raked(std::pair<uint64_t, uint64_t> coord) {
    if (isStart && isFill) {
        return myField.ShootAtShip(coord);
    }

    return EnumGames::TypeShot::Miss;
}

std::pair<uint64_t, uint64_t> Game::Shooting() {
    if (isStart && isFill) {
        return usingStrategy->Shooting(enemyField);
    }

    return {0, 0};
}

EnumGames::ResultCommand Game::SetResultShoot(EnumGames::TypeShot shotStatus) {
    if (isStart && isFill) {
        if (shotStatus == EnumGames::TypeShot::Hit) {
            usingStrategy->UpdateLastSuccefulShot(enemyField.GetCoordLastShot());
        } else if (shotStatus == EnumGames::TypeShot::Kill) {
            usingStrategy->UpdateLastSuccefulShot(enemyField.GetCoordLastShot());
            usingStrategy->ClearSuccefulsShots(enemyField);
        } else if (shotStatus == EnumGames::TypeShot::Miss) {
            //Something?
        } else {
            assert(0 && "Add some cases there");
        }

        return EnumGames::ResultCommand::Correct;
    }

    return EnumGames::ResultCommand::Failed;
}

bool Game::IsFinished() {
    return IsLose() || IsWin();
}

bool Game::IsLose() {
    if (isStart && isFill) {
        bool flag = true;
        for (uint8_t i = Ship::maximumSizeShip; i > 0; --i) {
            if (myField.GetCountShip(i)) {
                flag = false;
            }
        }
        return flag;
    }

    return false;
}

bool Game::IsWin() {
    if (isStart && isFill) {
        bool flag = true;
        for (uint8_t i = Ship::maximumSizeShip; i > 0; --i) {
            if (enemyField.GetCountShip(i)) {
                flag = false;
            }
        }

        return flag;
    }

    return false;
}

EnumGames::ResultCommand Game::Dump(std::string path) {
    if (isFill) {
        std::string nameFile;
        if (path[path.size() - 1] == '\\' || path[path.size() - 1] == '/') {
            nameFile = path + "Dump.txt";
        } else {
            nameFile = path + "/Dump.txt";
        }

        std::ofstream file(nameFile);

        if (!file.is_open()) {
            return EnumGames::ResultCommand::Failed;
        }

        file << rules.width << ' ' << rules.height << '\n';

        std::vector<std::string> ships = myField.GetPosShips();

        for (uint64_t i = 0; i < ships.size(); ++i) {
            file << ships[i] << '\n';
        }

        return EnumGames::ResultCommand::Correct;
    }

    return  EnumGames::ResultCommand::Failed;
}

EnumGames::ResultCommand Game::Load(std::string path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        return EnumGames::ResultCommand::Failed;
    }

    std::string word;
    file >> word;
    rules.width = std::stoull(word);

    file >> word;
    rules.height = std::stoul(word);

    while (file >> word) {
        uint8_t sizeShip = std::stoul(word);
        if (sizeShip > Ship::maximumSizeShip) {
            return EnumGames::ResultCommand::Failed;
        }

        ++rules.counterShip[sizeShip - 1];

        file >> word;
        EnumGames::Rotation rot = Ship().ConvertStringToRotation(word);

        std::pair<uint64_t, uint64_t> coord;
        file >> word;
        coord.first = std::stoul(word);

        file >> word;
        coord.second = std::stoul(word);
        myField.SetShip(coord, Ship(rot, sizeShip), true);
    }

    for (uint8_t size = Ship::maximumSizeShip; size > 0; --size) {
        myField.SetCountShip(size, rules.counterShip[size - 1]);
    }

    for (uint8_t size = Ship::maximumSizeShip; size > 0; --size) {
        enemyField.SetCountShip(size, rules.counterShip[size - 1]);
    }

    isFill = true;

    return EnumGames::ResultCommand::Correct;
}

bool Game::IsCorrectField() {
    int64_t AllCells = rules.height * rules.width;
    const uint8_t CellsStartEnd = 6;

    for (uint8_t i = Ship::maximumSizeShip; i > 0; --i) {
        AllCells -= (CellsStartEnd + 2 * i) * GetCount(i);
    }

    return AllCells > 0;
}

Game::~Game() {
    if (usingStrategy) {
        delete usingStrategy;
    }
    
    usingStrategy = nullptr;
}