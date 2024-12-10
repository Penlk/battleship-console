#pragma once
#include <cinttypes>
#include <unordered_map>
#include <bitset>

enum ResultCommand {Exit, Correct, Failed};

class Ship {
public:
    enum Rotation {Vertical, Horizontal};

    Ship(std::pair<uint64_t, uint64_t> coord, Rotation rotate, uint8_t sizeShip);

    Ship(std::pair<uint64_t, uint64_t> coord, const std::string& rotate, uint8_t sizeShip);

    std::string ConvertRotationToString();

    Rotation ConvertStringToRotation(std::string rotate);

private:
    std::pair<uint64_t, uint64_t> pos;
    uint8_t sizeShip;
    Rotation rotation;

    static const int16_t maximumSizeShip = 4;
    std::bitset<maximumSizeShip> CellExists;
};

class FieldParent {
protected:
    uint64_t width;
    uint64_t height;
    uint64_t counterShip[4];

    struct PairHash {
        std::size_t operator()(const std::pair<uint64_t, uint64_t>& p) const {
            return std::hash<uint64_t>()(p.first) ^ (std::hash<uint64_t>()(p.second) << 1);
        }
    };

public:
    bool SetWidth(uint64_t width);

    bool SetHeight(uint64_t height);

    uint64_t GetWidth();

    uint64_t GetHeight();
};


class FieldProgram : public FieldParent {
private:
    std::unordered_map<std::pair<uint64_t, uint64_t>, Ship, PairHash> data;
public:
    bool SetShip(std::pair<uint64_t, uint64_t> key, Ship ship);

    bool 
};

class FieldEnemy : public FieldParent {
private:
    static const uint16_t sizeSide = (64 * 64);
    std::unordered_map<std::pair<uint64_t, uint64_t>, std::bitset<sizeSide>*, PairHash> rakedCells;
public:
};

struct Rules {
    uint64_t width = 0;
    uint64_t height = 0;
    uint64_t counterShip[4]{0};
};

class Strategy {
public:
    enum NameStrategies {Ordered, Custom};

    virtual std::pair<uint64_t, uint64_t> Shooting(const FieldEnemy& field) = 0;
    
    virtual void PlacementShips(const FieldProgram& field) = 0;

    virtual void MasterRules(Rules& rules) = 0;
};

class StrategyNo1 : public Strategy {

};

class StrategyOrder : public Strategy {

};

class Game {
public:
    enum TypeShot {Miss, Hit, Kill};
    enum Roles {Nobody, Slave, Master};

    std::string ConvertTypeShotToString(TypeShot shot);

    TypeShot ConvertStringToTypeShot(std::string);

    ResultCommand SetRole(Roles);

    ResultCommand Start();

    ResultCommand Stop();

    ResultCommand SetWidth(uint64_t width);

    ResultCommand SetHeight(uint64_t height);

    ResultCommand SetCount(int8_t sizeShip, uint64_t count);

    std::pair<uint64_t, uint64_t> GetWidth();

    std::pair<uint64_t, uint64_t> GetHeight();

    uint64_t GetCount(int8_t sizeShip);

    ResultCommand SetStrategy(Strategy::NameStrategies name);

    TypeShot Raked(std::pair<uint64_t, uint64_t> coord);

    std::pair<uint64_t, uint64_t> Shooting();

    ResultCommand SetResultShoot(TypeShot shotStatus);

    bool IsFinished();

    bool IsWin();

    bool IsLose();

    ResultCommand Dump(std::string path);

    ResultCommand Load(std::string path);

    ~Game() {
        if (usingStrategy) {
            delete usingStrategy;
        }
        
        usingStrategy = nullptr;
    }
private:
    Rules rules;
    FieldEnemy enemiesField;
    FieldProgram myField;
    Strategy* usingStrategy = nullptr;
    bool isStart = false;
    
    Roles MyRole = Roles::Nobody;

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
};