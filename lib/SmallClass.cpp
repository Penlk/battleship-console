#include "SmallClass.h"
#include <cassert>

Ship::Ship(EnumGames::Rotation rotate, uint8_t sizeShip) {
    rotation = rotate;
    this->sizeShip = sizeShip;
    for (int8_t i = 0; i < sizeShip; ++i) {
        CellExists[i] = 1;
    }
}

Ship::Ship(const std::string& rotate, uint8_t sizeShip) {
    rotation = ConvertStringToRotation(rotate);
    this->sizeShip = sizeShip;
}

bool Ship::ShootCell(uint8_t i) {
    if (!CellExists[i]) {
        return false;
    }
    CellExists[i] = 0;
    return true;
}

std::string Ship::ConvertRotationToString() {
    if (rotation == EnumGames::Rotation::Horizontal) {
        return "h";
    } else if (rotation == EnumGames::Rotation::Vertical) {
        return "v";
    } else {
        assert(0 && 
        "Unknown rotation, please add more descriptions for method Ship::ConvertRotationToString");
    }

    return "F";
}

EnumGames::Rotation Ship::ConvertStringToRotation(std::string rotate) {
    if (rotate == "h") {
        return EnumGames::Rotation::Horizontal;
    } else if (rotate == "v") {
        return EnumGames::Rotation::Vertical;
    } else {
        assert(0 && "Unknown rotation");
    }

    return EnumGames::Rotation::Horizontal;
}

bool Ship::IsKill() {
    for (uint16_t i = 0; i < maximumSizeShip; ++i) {
        if (CellExists[i]) {
            return false;
        }
    }
    return true;
}

uint8_t Ship::GetSize() {
    return sizeShip;
}

EnumGames::Rotation Ship::GetRotation() {
    return rotation;
}

uint64_t DynamicBitMatrix::ByteIndex(std::pair<uint64_t, uint64_t> coord) const {
    assert(coord.first < width && coord.second < height && "Out of range");
    return (coord.second * width + coord.first) / 8;
}

uint8_t DynamicBitMatrix::BitOffset(std::pair<uint64_t, uint64_t> coord) const {
    return (coord.second * width + coord.first) % 8;
}

DynamicBitMatrix::DynamicBitMatrix(uint64_t width, uint64_t height)
    : width(width), height(height), 
        bits((width * height + 7) / 8, 0) {}

void DynamicBitMatrix::Set(std::pair<uint64_t, uint64_t> coord, bool value) {
    uint64_t byteIndex = ByteIndex(coord);
    uint8_t bitOffset = BitOffset(coord);

    if (value) {
        bits[byteIndex] |= (1 << bitOffset);
    } else {
        bits[byteIndex] &= ~(1 << bitOffset);
    }
}

void DynamicBitMatrix::Reset(std::pair<uint64_t, uint64_t> coord) {
    Set(coord, false);
}

bool DynamicBitMatrix::GetValue(std::pair<uint64_t, uint64_t> coord) const {
    uint64_t byteIndex = ByteIndex(coord);
    uint8_t bitOffset = BitOffset(coord);

    return (bits[byteIndex] >> bitOffset) & 1;
}