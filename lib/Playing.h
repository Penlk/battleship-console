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
public:
    void SetWidth(uint64_t width);

    void SetHeight(uint64_t height);

    uint64_t GetWidth();

    uint64_t GetHeight();
};

class FieldProgram : public FieldParent {
private:
    std::unordered_map<std::pair<uint64_t, uint64_t>, Ship> data;
public:
};

class FieldEnemy : public FieldParent {
private:
    std::unordered_map<std::pair<uint64_t, uint64_t>, std::bitset<4096>*> rakedCells;
public:
};

class Game {
private:

public:
};