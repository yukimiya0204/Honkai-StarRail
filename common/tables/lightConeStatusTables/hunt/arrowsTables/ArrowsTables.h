#pragma once

#include "../../../LightConeTable.h"

class ArrowsTables : public LightConeTable {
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
