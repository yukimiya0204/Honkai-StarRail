#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class InTheNightTables : public lightconeTable {
public:
    InTheNightTables();
    ~InTheNightTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return InTheNight_DmgBoostTable.Get(); }
    float getCritRateBoostTables() const { return InTheNight_CritRateBoostTable.Get(); }
    float getUltCritDmgBoostTables() const { return InTheNight_UltCritDmgBoostTable.Get(); }
    int getThreshold() const { return threshold; }
    int getSpeed() const { return speed; }
    int getMaxStacks() const { return maxStacks; }

private:
    const LightconeTable InTheNight_DmgBoostTable;
    const LightconeTable InTheNight_CritRateBoostTable;
    const LightconeTable InTheNight_UltCritDmgBoostTable;
    int threshold = 100;
    int speed = 10;
    int maxStacks = 6;
    
};
