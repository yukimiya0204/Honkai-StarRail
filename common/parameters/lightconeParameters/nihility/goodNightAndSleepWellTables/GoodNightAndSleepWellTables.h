#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : GoodNightAndSleepWellTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get

class GoodNightAndSleepWellTables : public lightconeTable {
public:
    GoodNightAndSleepWellTables();
    ~GoodNightAndSleepWellTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return goodNightAndSleepWell_DmgBoostTable.Get(); }

private:
    LightconeTable goodNightAndSleepWell_DmgBoostTable;
};
