#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class GoodNightAndSleepWellTables : public lightconeTable {
public:
    GoodNightAndSleepWellTables();
    ~GoodNightAndSleepWellTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return goodNightAndSleepWell_DmgBoostTable.Get(); }

private:
    LightconeTable goodNightAndSleepWell_DmgBoostTable;
};
