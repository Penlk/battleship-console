#pragma once
#include <cinttypes>
#include <unordered_map>
#include <bitset>
#include <cassert>
#include <iostream>

#pragma pack(push, 1)

enum ResultCommand {Exit, Correct, Failed};
enum TypeShot {Miss, Hit, Kill};

class Ship {
public:
    static const uint16_t maximumSizeShip = 4;
    enum Rotation {Vertical, Horizontal};

    Ship() = default;

    Ship(Rotation rotate, uint8_t sizeShip);

    Ship(const std::string& rotate, uint8_t sizeShip);

    bool ShootCell(uint8_t i);

    std::string ConvertRotationToString();

    Rotation ConvertStringToRotation(std::string rotate);

    bool IsKill();

private:
    uint8_t sizeShip;
    Rotation rotation;

    std::bitset<maximumSizeShip> CellExists;
};

class DynamicBitMatrix {
private:
    uint64_t width, height;
    std::vector<uint8_t> bits;

    uint64_t ByteIndex(uint64_t x, uint64_t y) const {
        assert(x < width && y < height && "Out of range");
        return (y * width + x) / 8;
    }

    uint8_t BitOffset(uint64_t x, uint64_t y) const {
        return (y * width + x) % 8;
    }

public:
    DynamicBitMatrix(uint64_t width, uint64_t height)
        : width(width), height(height), 
          bits((width * height + 7) / 8, 0) {}

    void Set(uint64_t x, uint64_t y, bool value = true) {
        uint64_t byteIndex = ByteIndex(x, y);
        uint8_t bitOffset = BitOffset(x, y);

        if (value) {
            bits[byteIndex] |= (1 << bitOffset);
        } else {
            bits[byteIndex] &= ~(1 << bitOffset);
        }
    }

    void Reset(uint64_t x, uint64_t y) {
        Set(x, y, false);
    }

    bool GetValue(uint64_t x, uint64_t y) const {
        uint64_t byteIndex = ByteIndex(x, y);
        uint8_t bitOffset = BitOffset(x, y);

        return (bits[byteIndex] >> bitOffset) & 1;
    }

    void Print() const {
        for (uint64_t y = 0; y < height; ++y) {
            for (uint64_t x = 0; x < width; ++x) {
                std::cout << GetValue(x, y);
            }
            std::cout << '\n';
        }
    }
};

class FieldParent {
protected:
    uint64_t width;
    uint64_t height;
    uint64_t counterShip[4];

    struct PairHash {
        uint64_t operator()(const std::pair<uint64_t, uint64_t>& p) const {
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

    TypeShot CheckNearbyShip(std::pair<uint64_t, uint64_t> coord);
};

class FieldEnemy : public FieldParent {
private:
    DynamicBitMatrix rakedCells;
public:
    bool Shoot(std::pair<uint64_t, uint64_t> coord);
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

    virtual ~Strategy() = default;
};

class StrategyNo1 : public Strategy {

};

class StrategyOrder : public Strategy {

};


class Game {
public:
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

#pragma pack(pop)