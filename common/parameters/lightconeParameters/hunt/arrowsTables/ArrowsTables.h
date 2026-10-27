#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ArrowsTables : public lightconeTable {
public:
    ArrowsTables();
    ~ArrowsTables();

    void Inititalize(int* level) override;
    float getCritRateTables() const { return Arrows_CritRateTable.Get(); }
    float getCritRateBoostValue() const { return critRateBoost; }

    float& getCritRateBoost() { return critRateBoost; }

private:
    LightconeTable Arrows_CritRateTable;
    float critRateBoost = 0;
};
