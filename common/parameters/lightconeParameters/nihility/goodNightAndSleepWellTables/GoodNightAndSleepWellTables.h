#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class GoodNightAndSleepWellTables : public lightconeTable {
public:
    GoodNightAndSleepWellTables();
    ~GoodNightAndSleepWellTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return GoodNightAndSleepWell_DmgBoostTable.Get(); }

private:
    LightconeTable GoodNightAndSleepWell_DmgBoostTable;
};
