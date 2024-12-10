#include <cassert>
#include <cinttypes>
#include <string>
#include "Playing.h"

Ship::Ship(std::pair<uint64_t, uint64_t> coord, Rotation rotate, uint8_t sizeShip) {
    pos = coord;
    rotation = rotate;
    this->sizeShip = sizeShip;
}

Ship::Ship(std::pair<uint64_t, uint64_t> coord, const std::string& rotate, uint8_t sizeShip) {
    pos = coord;
    rotation = ConvertStringToRotation(rotate);
    this->sizeShip = sizeShip;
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
}

Ship::Rotation Ship::ConvertStringToRotation(std::string rotate) {
    if (rotate == "h") {
        return Rotation::Horizontal;
    } else if (rotate == "v") {
        return Rotation::Vertical;
    } else {
        assert(0 && "Unknown rotation");
    }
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