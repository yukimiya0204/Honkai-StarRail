#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ReturnToDarknessTables : public lightconeTable {
public:
    ReturnToDarknessTables();
    ~ReturnToDarknessTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return ReturnToDarkness_CritRateBoostTable.Get(); }
    float getBaseRateTables() const { return ReturnToDarkness_BaseRateTable.Get(); }

private:
    LightconeTable ReturnToDarkness_CritRateBoostTable;
    LightconeTable ReturnToDarkness_BaseRateTable;
};
