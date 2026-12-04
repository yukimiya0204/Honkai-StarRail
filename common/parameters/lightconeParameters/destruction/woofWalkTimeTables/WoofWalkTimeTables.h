#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : WoofWalkTimeTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getDmgBoostTables

class WoofWalkTimeTables : public lightconeTable {
public:
    WoofWalkTimeTables();
    ~WoofWalkTimeTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return woofWalkTime_AtkBoostTable.Get(); }
    float getDmgBoostTables() const { return woofWalkTime_DmgBoostTable.Get(); }

private:
    LightconeTable woofWalkTime_AtkBoostTable;
    LightconeTable woofWalkTime_DmgBoostTable;
};
