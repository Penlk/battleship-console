#include <cassert>
#include <cinttypes>
#include <string>
#include "Playing.h"

Ship::Ship(Rotation rotate, uint8_t sizeShip) {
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
    if (rotation == Rotation::Horizontal) {
        return "h";
    } else if (rotation == Rotation::Vertical) {
        return "v";
    } else {
        assert(0 && 
        "Unknown rotation, please add more descriptions for method Ship::ConvertRotationToString");
    }

    return "F";
}

Ship::Rotation Ship::ConvertStringToRotation(std::string rotate) {
    if (rotate == "h") {
        return Rotation::Horizontal;
    } else if (rotate == "v") {
        return Rotation::Vertical;
    } else {
        assert(0 && "Unknown rotation");
    }

    return Rotation::Horizontal;
}

bool Ship::IsKill() {
    for (uint16_t i = 0; i < maximumSizeShip; ++i) {
        if (CellExists[i]) {
            return false;
        }
    }
    return true;
}

bool FieldParent::SetWidth(uint64_t width) {
    if (width <= 0) {
        return false;
    }

    this->width = width;
    //TODO
    return true;
}

bool FieldParent::SetHeight(uint64_t height) {
    if (height <= 0) {
        return false;
    }

    this->height = height;
    //TODO
    return true;
}

uint64_t FieldParent::GetWidth() {
    return width;
}

uint64_t FieldParent::GetHeight() {
    return height;
}

bool FieldProgram::SetShip(std::pair<uint64_t, uint64_t> key, Ship ship) {
    if (data.contains(key)) {
        return false;
    }

    data[key] = ship;
    return true;
}

TypeShot FieldProgram::CheckNearbyShip(std::pair<uint64_t, uint64_t> coord) {
    for (int8_t x = 0; x < Ship::maximumSizeShip; ++x) {
        if (coord.first >= x && data.contains({(uint64_t)coord.first - x, coord.second})) {
            Ship& thisShip = data[{(uint64_t)coord.first - x, coord.second}];
            if (thisShip.ShootCell(Ship::maximumSizeShip - x - 1)) {
                if (thisShip.IsKill()) {
                    return TypeShot::Kill;
                }

                return TypeShot::Hit;
            } else {
                return TypeShot::Miss;
            }
        }
    }

    for (int8_t y = 0; y < Ship::maximumSizeShip; ++y) {
        if (coord.first >= y && data.contains({(uint64_t)coord.first, coord.second - y})) {
            Ship& thisShip = data[{(uint64_t)coord.first, coord.second - y}];
            if (thisShip.ShootCell(Ship::maximumSizeShip - y - 1)) {
                if (thisShip.IsKill()) {
                    return TypeShot::Kill;
                }

                return TypeShot::Hit;
            } else {
                return TypeShot::Miss;
            }
        }
    }

    return TypeShot::Miss;
}