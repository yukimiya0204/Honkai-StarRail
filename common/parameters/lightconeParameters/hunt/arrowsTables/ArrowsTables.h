#pragma once

#include "../../../LightconeTable.h"

class ArrowsTables : public lightconeTable {
public:
    ArrowsTables();
    ~ArrowsTables();

    void Inititalize(int* level) override;
    float getCritRateTables() const { return Arrows_CritRateTable.Get(); }
    float getCritRateBoostValue() const { return CritRateBoost; }

    float& getCritRateBoost() { return CritRateBoost; }

private:
    TrajectoryTable Arrows_CritRateTable;
    float CritRateBoost = 0;
};
