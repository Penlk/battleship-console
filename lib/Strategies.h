#pragma once
#include <vector>
#include "Fields.h"

class Strategy {
public:
    virtual std::pair<uint64_t, uint64_t> Shooting(FieldEnemy& field) = 0;
    
    virtual void PlacementShips(FieldProgram& field) = 0;

    virtual void MasterRules(Rules& rules) = 0;

    virtual ~Strategy() = default;

    void UpdateLastSuccefulShot(std::pair<uint64_t, uint64_t> coord);

    void ClearSuccefulsShots(FieldEnemy& field);
protected:
    std::vector<std::pair<uint64_t, uint64_t>> lastSuccefulShotsToShip;
};

class StrategyNo1 : public Strategy {
public:
    std::pair<uint64_t, uint64_t> Shooting(FieldEnemy& field) override;

    void PlacementShips(FieldProgram& field) override;

    void MasterRules(Rules& rules) override;
private:
    uint64_t lastRow = 0;
    uint8_t diag = 4;
};

class StrategyOrder : public Strategy {
public:
    std::pair<uint64_t, uint64_t> Shooting(FieldEnemy& field) override;
    
    void PlacementShips(FieldProgram& field) override;

    void MasterRules(Rules& rules) override;
private:
    std::pair<uint64_t, uint64_t> lastShotOrdered = {-1, -1};
};