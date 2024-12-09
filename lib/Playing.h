#pragma once
#include <cinttypes>
#include <unordered_map>
#include <bitset>

class Ship {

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
    void SetWidth(uint64_t width);

    void SetHeight(uint64_t height);

    uint64_t GetWidth();

    uint64_t GetHeight();
};


class FieldProgram : public FieldParent {
private:
    std::unordered_map<std::pair<uint64_t, uint64_t>, Ship, PairHash> data;
public:
};

class FieldEnemy : public FieldParent {
private:
    static const uint16_t sizeSide = (64 * 64);
    std::unordered_map<std::pair<uint64_t, uint64_t>, std::bitset<sizeSide>*, PairHash> rakedCells;
public:
};

struct Rules {
    uint64_t width;
    uint64_t height;
    uint64_t counterShip[4];
};

class Strategy {
public:
    virtual std::pair<uint64_t, uint64_t> Shooting(const FieldEnemy& field) = 0;
    
    virtual void PlacementShips(const FieldProgram& field) = 0;

    virtual void MasterRules(Rules& rules) = 0;
};

class StrategyNo1 : public Strategy {

};

class StrategyOrder : public Strategy {

};

class Game {
private:
    Rules rules;
    FieldEnemy enemiesField;
    FieldProgram myField;
    Strategy* usingStrategy = nullptr;

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
public:
    void MasterRules();

    ~Game() {
        if (usingStrategy) {
            delete usingStrategy;
        }
        
        usingStrategy = nullptr;
    }
};