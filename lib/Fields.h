#pragma once
#include <cinttypes>
#include <unordered_map>
#include "SmallClass.h"
#include "Enums.h"

#pragma pack(push, 1)
class ParentField {

public:
    bool SetWidth(uint64_t width);

    bool SetHeight(uint64_t height);

    uint64_t GetWidth() const;

    uint64_t GetHeight() const;

    void SetCountShip(uint8_t sizeShip, uint64_t count);

    uint64_t GetCountShip(uint8_t shipSize) const;

    void DecreaseCountShip(uint8_t shipSize);
protected:
    uint64_t width;
    uint64_t height;
    uint64_t counterShip[Ship::maximumSizeShip];

    struct PairHash {
        uint64_t operator()(const std::pair<uint64_t, uint64_t>& p) const {
            return std::hash<uint64_t>()(p.first) ^ (std::hash<uint64_t>()(p.second) << 1);
        }
    };
};

class ProgramField : public ParentField {
private:
    std::unordered_map<std::pair<uint64_t, uint64_t>, Ship, PairHash> data;
public:
    bool SetShip(std::pair<uint64_t, uint64_t> key, Ship ship, bool flagLoad = false);

    bool CheckNearbyShip(std::pair<uint64_t, uint64_t> coord);

    bool ShipOneNearbyOtherShip(std::pair<uint64_t, uint64_t> coord);

    EnumGames::TypeShot ShootAtShip(std::pair<uint64_t, uint64_t> coord);

    std::vector<std::string> GetPosShips();

    void ClearData();
};

class EnemyField : public ParentField {
private:
    std::pair<uint64_t, uint64_t> lastShot = {0, 0};

    DynamicBitMatrix rakedCells;
public:
    bool SetRakedCells();

    bool Shoot(std::pair<uint64_t, uint64_t> coord);

    bool IsShoot(std::pair<uint64_t, uint64_t> coord) const;

    std::pair<uint64_t, uint64_t> GetCoordLastShot();

    void SetCellsNearby(std::pair<uint64_t, uint64_t> coord);
};

#pragma pack(pop)