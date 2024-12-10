#pragma once
#include <cinttypes>
#include <unordered_map>
#include <bitset>
#include <vector>
#include <cassert>
#include <iostream>
#include "Enums.h"
#include "Fields.h"
#include "SmallClass.h"
#include "Strategies.h"
#include "Functions.h"

#pragma pack(push, 1)

class Game {
public:
    Game() = default;

    enum Roles {Nobody, Slave, Master};

    EnumGames::ResultCommand SetRole(Roles);

    EnumGames::ResultCommand Start();

    EnumGames::ResultCommand Stop();

    EnumGames::ResultCommand SetWidth(uint64_t width);

    EnumGames::ResultCommand SetHeight(uint64_t height);

    EnumGames::ResultCommand SetCount(int8_t sizeShip, uint64_t count);

    uint64_t GetWidth();

    uint64_t GetHeight();

    uint64_t GetCount(int8_t sizeShip);

    EnumGames::ResultCommand SetStrategy(EnumGames::NameStrategies name);

    EnumGames::TypeShot Raked(std::pair<uint64_t, uint64_t> coord);
//Не забудь обновить все классы с ним связанные
    std::pair<uint64_t, uint64_t> Shooting();
//То же самое
    EnumGames::ResultCommand SetResultShoot(EnumGames::TypeShot shotStatus);

    bool IsFinished();

    bool IsWin();

    bool IsLose();

    EnumGames::ResultCommand Dump(std::string path);

    EnumGames::ResultCommand Load(std::string path);

    ~Game();

private:
    Rules rules;
    FieldEnemy enemyField;
    FieldProgram myField;
    Strategy* usingStrategy = new StrategyNo1();
    bool isStart = false;
    bool isFill = false;
    
    Roles MyRole = Roles::Nobody;

    bool IsCorrectField();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
};

#pragma pack(pop)