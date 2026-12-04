#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ReturnToDarknessTables :
//
//@class : detail
// @@
//
//@class public
// @func : getCritRateBoostTables
// @func : Get
// @func : getBaseRateTables

class ReturnToDarknessTables : public lightconeTable {
public:
    ReturnToDarknessTables();
    ~ReturnToDarknessTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return returnToDarkness_CritRateBoostTable.Get(); }
    float getBaseRateTables() const { return returnToDarkness_BaseRateTable.Get(); }

private:
    LightconeTable returnToDarkness_CritRateBoostTable;
    LightconeTable returnToDarkness_BaseRateTable;
};
