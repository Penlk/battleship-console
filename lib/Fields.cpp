#include "Fields.h"
#include "Enums.h"
#include "Functions.h"

bool ParentField::SetWidth(uint64_t width) {
    if (width <= 0) {
        return false;
    }

    this->width = width;
    return true;
}

bool ParentField::SetHeight(uint64_t height) {
    if (height <= 0) {
        return false;
    }

    this->height = height;
    return true;
}

void ParentField::SetCountShip(uint8_t sizeShip, uint64_t count) {
    assert(sizeShip <= Ship::maximumSizeShip);

    counterShip[sizeShip - 1] = count;
}

uint64_t ParentField::GetWidth() const {
    return width;
}

uint64_t ParentField::GetHeight() const {
    return height;
}

uint64_t ParentField::GetCountShip(uint8_t shipSize) const {
    return counterShip[shipSize - 1];
}

void ParentField::DecreaseCountShip(uint8_t shipSize) {
    if (counterShip[shipSize - 1]) {
        --counterShip[shipSize - 1];
    }
}

bool ProgramField::SetShip(std::pair<uint64_t, uint64_t> key, Ship ship, bool flagLoad) {
    if (data.contains(key)) {
        return false;
    }

    if (!flagLoad && counterShip[ship.GetSize() - 1] <= 0) {
        return false;
    }

    --counterShip[ship.GetSize() - 1];
    data[key] = ship;
    return true;
}

bool ProgramField::CheckNearbyShip(std::pair<uint64_t, uint64_t> coord) {
    for (int8_t x = 0; x < Ship::maximumSizeShip; ++x) {
        if (coord.first >= x && 
            data.contains({static_cast<uint64_t>(coord.first - x), coord.second})) {

            return true;
        }
    }

    for (int8_t y = 0; y < Ship::maximumSizeShip; ++y) {
        if (coord.first >= y && 
            data.contains({coord.first, static_cast<uint64_t>(coord.second - y)})) {

            return true;
        }
    }

    return false;
}

bool ProgramField::ShipOneNearbyOtherShip(std::pair<uint64_t, uint64_t> coord) {
    for (int dx = -1; dx < 2; ++dx) {
        if (-1 * dx > coord.first && coord.first == width - 1) {
            continue;
        }

        for (int dy = -1; dy < 2; ++dy) {
            if (-1 * dy > coord.second && coord.second == height - 1) {
                continue;
            }

            if (CheckNearbyShip({coord.first + dx, coord.second + dy})) {
                return true;
            }
        }
    }

    return false;
}

EnumGames::TypeShot ProgramField::ShootAtShip(std::pair<uint64_t, uint64_t> coord) {
    for (int8_t x = 0; x < Ship::maximumSizeShip; ++x) {
        if (coord.first >= x && 
            data.contains({static_cast<uint64_t>(coord.first - x), coord.second})) {

            Ship& thisShip = data[{static_cast<uint64_t>(coord.first - x), coord.second}];

            if (thisShip.ShootCell(thisShip.GetSize() - x - 1)) {
                if (thisShip.IsKill()) {
                    --counterShip[thisShip.GetSize() - 1];
                    return EnumGames::TypeShot::Kill;
                }

                return EnumGames::TypeShot::Hit;
            } else {
                return EnumGames::TypeShot::Miss;
            }
        }
    }

    for (int8_t y = 0; y < Ship::maximumSizeShip; ++y) {
        if (coord.first >= y && 
            data.contains({coord.first, static_cast<uint64_t>(coord.second - y)})) {

            Ship& thisShip = data[{coord.first, coord.second - y}];

            if (thisShip.ShootCell(Ship::maximumSizeShip - y - 1)) {
                if (thisShip.IsKill()) {
                    return EnumGames::TypeShot::Kill;
                }

                return EnumGames::TypeShot::Hit;
            } else {
                return EnumGames::TypeShot::Miss;
            }
        }
    }

    return EnumGames::TypeShot::Miss;
}

std::vector<std::string> ProgramField::GetPosShips() {
    std::vector<std::string> result;
    for (auto& pair : data) {
        std::string infoShip = std::to_string(pair.second.GetSize()) + " " + 
        pair.second.ConvertRotationToString() + " " + PairToString(pair.first);

        result.push_back(infoShip);
    }

    return result;
}

void ProgramField::ClearData() {
    data.clear();
    data.rehash(0);
}

bool EnemyField::SetRakedCells() {
    rakedCells = DynamicBitMatrix(width, height);
    return true;
}

bool EnemyField::Shoot(std::pair<uint64_t, uint64_t> coord) {
    if (rakedCells.GetValue(coord)) {
        return false;
    }

    rakedCells.Set(coord);
    lastShot = coord;
    return true;
}

void EnemyField::SetCellsNearby(std::pair<uint64_t, uint64_t> coord) {
    for (int dx = -1; dx < 2; ++dx) {
        if (-1 * dx > coord.first || coord.first == width - 1) {
            continue;
        }

        for (int dy = -1; dy < 2; ++dy) {
            if (-1 * dy > coord.second || coord.second == height - 1) {
                continue;
            }

            Shoot({static_cast<uint64_t>(dx + coord.first),
                static_cast<uint64_t>(dy + coord.second)});
        }
    }
}

std::pair<uint64_t, uint64_t> EnemyField::GetCoordLastShot() {
    return lastShot;
}

bool EnemyField::IsShoot(std::pair<uint64_t, uint64_t> coord) const {
    return rakedCells.GetValue(coord);
}