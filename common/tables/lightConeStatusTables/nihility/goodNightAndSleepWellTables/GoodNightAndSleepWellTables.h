#pragma once

#include "../../../LightConeTable.h"

class GoodNightAndSleepWellTables : public LightConeTable {
public:
    GoodNightAndSleepWellTables();
    ~GoodNightAndSleepWellTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return GoodNightAndSleepWell_DmgBoostTable.Get(); }

private:
    TrajectoryTable GoodNightAndSleepWell_DmgBoostTable;
};
