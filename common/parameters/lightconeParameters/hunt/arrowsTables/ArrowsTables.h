#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ArrowsTables :
//
//@class : detail
// @@

class ArrowsTables : public lightconeTable {
public:
    ArrowsTables();
    ~ArrowsTables();

    void Inititalize(int* level) override;
    float getCritRateTables() const { return arrows_CritRateTable.Get(); }
    float getCritRateBoostValue() const { return critRateBoost; }

    float& getCritRateBoost() { return critRateBoost; }

private:
    LightconeTable arrows_CritRateTable;
    float critRateBoost = 0;
};
