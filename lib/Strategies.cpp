#include <cstdlib>
#include <ctime>
#include "Strategies.h"
#include "Enums.h"

void Strategy::UpdateLastSuccefulShot(std::pair<uint64_t, uint64_t> coord) {
    lastSuccefulShotsToShip.push_back(coord);
}

void Strategy::ClearSuccefulsShots(FieldEnemy& field) {
    for (std::pair<uint64_t, uint64_t> el : lastSuccefulShotsToShip) {
        std::pair<uint64_t, uint64_t> coord = el;
        field.SetCellsNearby(coord);
    }

    lastSuccefulShotsToShip.clear();
}

std::pair<uint64_t, uint64_t> StrategyOrder::Shooting(FieldEnemy& field) {
    lastShotOrdered.first = (lastShotOrdered.first + 1) % field.GetWidth();
    lastShotOrdered.second = (lastShotOrdered.second + 1) % field.GetHeight();
    return lastShotOrdered;
}

void StrategyOrder::PlacementShips(FieldProgram& field) {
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

std::pair<uint64_t, uint64_t> StrategyNo1::Shooting(FieldEnemy& field) {
    uint64_t width = field.GetWidth();
    uint64_t height = field.GetHeight();

    if (lastSuccefulShotsToShip.size() == 0) {

        if (lastRow >= height) {
            lastRow = 0;
            --diag;
        }

        switch (diag) {
        case 4:
            for (; lastRow < height; ++lastRow) {
                for (uint64_t x = 3 - lastRow % 4; x < width; x += 4) {
                    std::pair<uint64_t, uint64_t> coord = {x, lastRow};
                    if (!field.IsShoot(coord)) {
                        field.Shoot(coord);
                        return coord;
                    }
                }
            }
            break;
        
        case 3:
            for (; lastRow < height; ++lastRow) {
                for (uint64_t x = 3 - (lastRow + 2) % 4; x < width; x += 4) {
                    std::pair<uint64_t, uint64_t> coord = {x, lastRow};
                    if (!field.IsShoot(coord)) {
                        field.Shoot(coord);
                        return coord;
                    }
                }
            }
            break;
        default:
            for (; lastRow < height; ++lastRow) {
                for (uint64_t x = lastRow % 2; x < width; x += 2) {
                    std::pair<uint64_t, uint64_t> coord = {x, lastRow};
                    if (!field.IsShoot(coord)) {
                        field.Shoot(coord);
                        return coord;
                    }
                }
            }
            break;
        }
    } else {
        EnumGames::Rotation rot = EnumGames::Rotation::Horizontal;

        if (lastSuccefulShotsToShip.size() >= 2) {
            if (lastSuccefulShotsToShip[0].first == lastSuccefulShotsToShip[1].first) {
                rot = EnumGames::Rotation::Vertical;
            } else {
                rot = EnumGames::Rotation::Horizontal;
            }
        }

        std::pair<uint64_t, uint64_t> maxCord = lastSuccefulShotsToShip[0];
        std::pair<uint64_t, uint64_t> minCord = lastSuccefulShotsToShip[0];

        for (uint8_t i = 0; i < lastSuccefulShotsToShip.size(); ++i) {
            maxCord.first = std::max(maxCord.first, lastSuccefulShotsToShip[i].first);
            maxCord.second = std::max(maxCord.second, lastSuccefulShotsToShip[i].second);
            minCord.first = std::min(minCord.first, lastSuccefulShotsToShip[i].first);
            minCord.second = std::min(minCord.second, lastSuccefulShotsToShip[i].second);
        }

        if (lastSuccefulShotsToShip.size() == 1) {
            std::pair<int8_t, int8_t> dcord[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

            for (uint8_t i = 0; i < 4; ++i) {
                if ((maxCord.first == 0 && dcord[i].first == -1) || (maxCord.first == field.GetWidth() - 1 && dcord[i].first == 1)) {
                    continue;
                }

                if ((maxCord.second == 0 && dcord[i].second == -1) || (maxCord.second == field.GetWidth() - 1 && dcord[i].second == 1)) {
                    continue;
                }

                if (!field.IsShoot({maxCord.first + dcord[i].first, maxCord.second + dcord[i].second})) {
                    field.Shoot({maxCord.first + dcord[i].first, maxCord.second + dcord[i].second});
                    return {maxCord.first + dcord[i].first, maxCord.second + dcord[i].second};
                }
            }
        }

        if (rot == EnumGames::Rotation::Horizontal) {
            if (maxCord.first == field.GetWidth() - 1 || field.IsShoot({maxCord.first + 1, maxCord.second})) {
                field.Shoot({minCord.first - 1, maxCord.second});
                return {minCord.first - 1, maxCord.second};
            } else if (minCord.first == 0 || field.IsShoot({minCord.first - 1, maxCord.second})) {
                field.Shoot({maxCord.first + 1, maxCord.second});
                return {maxCord.first + 1, maxCord.second};
            } else {
                field.Shoot({minCord.first - 1, maxCord.second});
                return {minCord.first - 1, maxCord.second};
            }
        } else if (rot == EnumGames::Rotation::Vertical) {
            if (maxCord.second == field.GetHeight() - 1 || field.IsShoot({maxCord.first, maxCord.second + 1})) {
                field.Shoot({maxCord.first, minCord.second - 1});
                return {maxCord.first, minCord.second - 1};
            } else if (minCord.second == 0 || field.IsShoot({maxCord.first, minCord.second - 1})) {
                field.Shoot({maxCord.first, maxCord.second + 1});
                return {maxCord.first, maxCord.second + 1};
            } else {
                field.Shoot({minCord.first, minCord.second - 1});
                return {minCord.first, minCord.second - 1};
            }
        }
    }

    return {0, 0};
}

void StrategyNo1::PlacementShips(FieldProgram& field) {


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