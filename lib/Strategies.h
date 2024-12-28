#pragma once
#include <vector>
#include "Fields.h"

class Strategy {
public:
    virtual std::pair<uint64_t, uint64_t> Shooting(EnemyField& field) = 0;
    
    virtual void PlacementShips(ProgramField& field) = 0;

    virtual void MasterRules(Rules& rules) = 0;

    virtual ~Strategy() = default;

    void UpdateLastSuccefulShot(std::pair<uint64_t, uint64_t> coord);

    void ClearSuccefulsShots(EnemyField& field);
protected:
    std::vector<std::pair<uint64_t, uint64_t>> lastSuccefulShotsToShip;
};

class StrategyNo1 : public Strategy {
public:
    std::pair<uint64_t, uint64_t> Shooting(EnemyField& field) override;

    void PlacementShips(ProgramField& field) override;

    void MasterRules(Rules& rules) override;
private:
    EnumGames::Rotation DetermineRotation() const;

    std::pair<uint64_t, uint64_t> HandleSingleSuccessfulShot(EnemyField& field,
    const std::pair<uint64_t, uint64_t>& maxCord);

    std::pair<uint64_t, uint64_t> HandleRotationShooting(EnemyField& field,
    const std::pair<uint64_t, uint64_t>& minCord, const std::pair<uint64_t, uint64_t>& maxCord,
    EnumGames::Rotation rotation);

    bool IsValidCoordinate(const std::pair<uint64_t, uint64_t>& coord, 
    const EnemyField& field) const;

    bool CanShoot(const EnemyField& field, const std::pair<uint64_t, uint64_t>& coord) const;

    std::pair<uint64_t, uint64_t> PerformShot(EnemyField& field, 
    const std::pair<uint64_t, uint64_t>& coord);

    uint64_t lastRow = 0;
    uint8_t diag = 4;
};

class StrategyOrder : public Strategy {
public:
    std::pair<uint64_t, uint64_t> Shooting(EnemyField& field) override;
    
    void PlacementShips(ProgramField& field) override;

    void MasterRules(Rules& rules) override;
private:
    std::pair<uint64_t, uint64_t> lastShotOrdered = {-1, -1};
};