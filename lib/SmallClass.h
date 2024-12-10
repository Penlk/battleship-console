#pragma once
#include <cinttypes>
#include <vector>
#include <string>
#include <bitset>
#include "Enums.h"


class Ship {
public:
    static const uint16_t maximumSizeShip = 4;

    Ship() = default;

    Ship(EnumGames::Rotation rotate, uint8_t sizeShip);

    Ship(const std::string& rotate, uint8_t sizeShip);

    bool ShootCell(uint8_t i);

    std::string ConvertRotationToString();

    EnumGames::Rotation ConvertStringToRotation(std::string rotate);

    bool IsKill();

    uint8_t GetSize();

    EnumGames::Rotation GetRotation();

private:
    uint8_t sizeShip;
    EnumGames::Rotation rotation;

    std::bitset<maximumSizeShip> CellExists;
};

class DynamicBitMatrix {
private:
    uint64_t width, height;
    std::vector<uint8_t> bits;

    uint64_t ByteIndex(std::pair<uint64_t, uint64_t> coord) const;

    uint8_t BitOffset(std::pair<uint64_t, uint64_t> coord) const;

public:
    DynamicBitMatrix(uint64_t width, uint64_t height);

    DynamicBitMatrix() = default;

    void Set(std::pair<uint64_t, uint64_t> coord, bool value = true);

    void Reset(std::pair<uint64_t, uint64_t> coord);

    bool GetValue(std::pair<uint64_t, uint64_t> coord) const;
};

struct Rules {
    uint64_t width = 0;
    uint64_t height = 0;
    uint64_t counterShip[Ship::maximumSizeShip]{0};
};