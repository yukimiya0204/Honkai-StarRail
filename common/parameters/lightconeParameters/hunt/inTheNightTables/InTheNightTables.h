#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : InTheNightTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get
// @func : getCritRateBoostTables
// @func : getUltCritDmgBoostTables
// @func : getThreshold
// @func : getSpeed
// @func : getMaxStacks

class InTheNightTables : public lightconeTable {
public:
    InTheNightTables();
    ~InTheNightTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return inTheNight_DmgBoostTable.Get(); }
    float getCritRateBoostTables() const { return inTheNight_CritRateBoostTable.Get(); }
    float getUltCritDmgBoostTables() const { return inTheNight_UltCritDmgBoostTable.Get(); }
    int getThreshold() const { return threshold; }
    int getSpeed() const { return speed; }
    int getMaxStacks() const { return maxStacks; }

private:
    const LightconeTable inTheNight_DmgBoostTable;
    const LightconeTable inTheNight_CritRateBoostTable;
    const LightconeTable inTheNight_UltCritDmgBoostTable;
    int threshold = 100;
    int speed = 10;
    int maxStacks = 6;
    
};
