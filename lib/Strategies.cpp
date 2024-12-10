#include <cstdlib>
#include <ctime>
#include "Strategies.h"
#include "Enums.h"

void Strategy::UpdateLastSuccefulShot(std::pair<uint64_t, uint64_t> coord) {
    lastSuccefulShotsToShip.push_back(coord);
}

void Strategy::ClearSuccefulsShots(EnemyField& field) {
    field.DecreaseCountShip(lastSuccefulShotsToShip.size());

    for (std::pair<uint64_t, uint64_t> el : lastSuccefulShotsToShip) {
        std::pair<uint64_t, uint64_t> coord = el;
        field.SetCellsNearby(coord);
    }

    lastSuccefulShotsToShip.clear();
}

std::pair<uint64_t, uint64_t> StrategyOrder::Shooting(EnemyField& field) {
    lastShotOrdered.first = (lastShotOrdered.first + 1) % field.GetWidth();
    lastShotOrdered.second = (lastShotOrdered.second + 1) % field.GetHeight();
    return lastShotOrdered;
}

void StrategyOrder::PlacementShips(ProgramField& field) {
    std::pair<uint64_t, uint64_t> cord = {0, 0};
    for (uint8_t i = Ship::maximumSizeShip; i > 1; --i) {
        bool rotate = false;
        for (uint64_t j = field.GetCountShip(i); j > 0; --j) {
            if (cord.first + i - 1 < field.GetWidth()) {
                field.SetShip(cord, Ship(EnumGames::Rotation::Horizontal, i));
                cord.first += i + 1;
            } else {
                cord = {0, cord.second + 2};
            }
        }
    }

    std::srand(std::time(nullptr));

    for (uint64_t c = field.GetCountShip(1); c > 0; --c) {

        std::pair<uint64_t, uint64_t> coord = {0, 0};

        while(field.ShipOneNearbyOtherShip(coord)) {
            coord.first = std::rand() % field.GetWidth();
            coord.second = std::rand() % field.GetHeight();
        }

        field.SetShip(coord, Ship(EnumGames::Rotation::Horizontal, 1));
    }
}

void StrategyOrder::MasterRules(Rules& rules) {
    rules.width = 10;
    rules.height = 10;
    rules.counterShip[0] = 4;
    rules.counterShip[1] = 3;
    rules.counterShip[2] = 2;
    rules.counterShip[3] = 1;
}

std::pair<uint64_t, uint64_t> StrategyNo1::Shooting(EnemyField& field) {
    uint64_t width = field.GetWidth();
    uint64_t height = field.GetHeight();

    if (lastSuccefulShotsToShip.size() == 0) {
        if (diag >= 3) {
            for (; lastRow < height; ++lastRow) {
                for (uint64_t x = (3 - (lastRow + (diag == 3 ? 2 : 0)) % 4); x < width; x += 4) {
                    std::pair<uint64_t, uint64_t> coord = {x, lastRow};
                    if (!field.IsShoot(coord)) {
                        field.Shoot(coord);
                        return coord;
                    }
                }
            }
            lastRow = 0;
            --diag;
        }

        for (; lastRow < height; ++lastRow) {
            for (uint64_t x = 0; x < width; ++x) {
                std::pair<uint64_t, uint64_t> coord = {x, lastRow};
                if (!field.IsShoot(coord)) {
                    field.Shoot(coord);
                    return coord;
                }
            }
        }
    } else {
        EnumGames::Rotation rotation = DetermineRotation();

        std::pair<uint64_t, uint64_t> maxCord = lastSuccefulShotsToShip[0];
        std::pair<uint64_t, uint64_t> minCord = lastSuccefulShotsToShip[0];

        for (uint8_t i = 0; i < lastSuccefulShotsToShip.size(); ++i) {
            maxCord.first = std::max(maxCord.first, lastSuccefulShotsToShip[i].first);
            maxCord.second = std::max(maxCord.second, lastSuccefulShotsToShip[i].second);
            minCord.first = std::min(minCord.first, lastSuccefulShotsToShip[i].first);
            minCord.second = std::min(minCord.second, lastSuccefulShotsToShip[i].second);
        }

        if (lastSuccefulShotsToShip.size() == 1) {
            return HandleSingleSuccessfulShot(field, maxCord);
        }

        return HandleRotationShooting(field, minCord, maxCord, rotation);
    }

    return {0, 0};
}

EnumGames::Rotation StrategyNo1::DetermineRotation() const {
    if (lastSuccefulShotsToShip.size() >= 2 &&
        lastSuccefulShotsToShip[0].first == lastSuccefulShotsToShip[1].first) {
        return EnumGames::Rotation::Vertical;
    }
    return EnumGames::Rotation::Horizontal;
}

std::pair<uint64_t, uint64_t> StrategyNo1::HandleSingleSuccessfulShot(EnemyField& field,
const std::pair<uint64_t, uint64_t>& maxCord) {

    std::pair<int8_t, int8_t> directions[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (int i = 0; i < 4; ++i) {
        auto newCoord = std::make_pair(maxCord.first + directions[i].first, maxCord.second + 
        directions[i].second);

        if (IsValidCoordinate(newCoord, field) && !field.IsShoot(newCoord)) {
            field.Shoot(newCoord);
            return newCoord;
        }
    }

    return {0, 0};
}

std::pair<uint64_t, uint64_t> StrategyNo1::HandleRotationShooting(EnemyField& field,
const std::pair<uint64_t, uint64_t>& minCord, const std::pair<uint64_t, uint64_t>& maxCord,
EnumGames::Rotation rotation) {
    if (rotation == EnumGames::Rotation::Horizontal) {
        if (CanShoot(field, {maxCord.first + 1, maxCord.second})) {
            return PerformShot(field, {maxCord.first + 1, maxCord.second});
        }
        return PerformShot(field, {minCord.first - 1, maxCord.second});
    }

    if (CanShoot(field, {maxCord.first, maxCord.second + 1})) {
        return PerformShot(field, {maxCord.first, maxCord.second + 1});
    }
    return PerformShot(field, {maxCord.first, minCord.second - 1});
}

bool StrategyNo1::IsValidCoordinate(const std::pair<uint64_t, uint64_t>& coord, 
const EnemyField& field) const {
    return coord.first < field.GetWidth() && coord.second < field.GetHeight();
}

bool StrategyNo1::CanShoot(const EnemyField& field, const std::pair<uint64_t, uint64_t>& coord) const {
    return IsValidCoordinate(coord, field) && !field.IsShoot(coord);
}

std::pair<uint64_t, uint64_t> StrategyNo1::PerformShot(EnemyField& field, 
const std::pair<uint64_t, uint64_t>& coord) {
    field.Shoot(coord);
    return coord;
}

void StrategyNo1::PlacementShips(ProgramField& field) {
    std::pair<uint64_t, uint64_t> cord = {0, 0};
    for (uint8_t i = Ship::maximumSizeShip; i > 1; --i) {
        bool rotate = false;
        for (uint64_t j = field.GetCountShip(i); j > 0; --j) {
            if (cord.first + i - 1 < field.GetWidth()) {
                field.SetShip(cord, Ship(EnumGames::Rotation::Horizontal, i));
                cord.first += i + 1;
            } else {
                cord = {0, cord.second + 2};
                field.SetShip(cord, Ship(EnumGames::Rotation::Horizontal, i));
            }
        }
    }

    std::srand(std::time(nullptr));

    for (uint64_t c = field.GetCountShip(1); c > 0; --c) {

        std::pair<uint64_t, uint64_t> coord = {0, 0};

        do {
            coord.first = std::rand() % field.GetWidth();
            coord.second = std::rand() % field.GetHeight();
        }
        while(field.ShipOneNearbyOtherShip(coord));

        field.SetShip(coord, Ship(EnumGames::Rotation::Horizontal, 1));
    }
}

void StrategyNo1::MasterRules(Rules& rules) {
    rules.width = 10;
    rules.height = 10;
    rules.counterShip[0] = 4;
    rules.counterShip[1] = 3;
    rules.counterShip[2] = 2;
    rules.counterShip[3] = 1;
}