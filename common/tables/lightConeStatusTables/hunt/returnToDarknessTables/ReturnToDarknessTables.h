#pragma once

#include "../../../LightConeTable.h"

class ReturnToDarknessTables : public LightConeTable {
public:
    ReturnToDarknessTables();
    ~ReturnToDarknessTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return ReturnToDarkness_CritRateBoostTable.Get(); }
    float getBaseRateTables() const { return ReturnToDarkness_BaseRateTable.Get(); }

private:
    TrajectoryTable ReturnToDarkness_CritRateBoostTable;
    TrajectoryTable ReturnToDarkness_BaseRateTable;
};
