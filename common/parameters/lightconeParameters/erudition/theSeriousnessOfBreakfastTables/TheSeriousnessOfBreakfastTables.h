#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheSeriousnessOfBreakfastTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get
// @func : getAtkBoostTables
// @func : getStackCountValue
// @func : getStackCount

class TheSeriousnessOfBreakfastTables : public lightconeTable {
public:
    TheSeriousnessOfBreakfastTables();
    ~TheSeriousnessOfBreakfastTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return theSeriousnessOfBreakfast_DmgBoostTable.Get(); }
    float getAtkBoostTables() const { return theSeriousnessOfBreakfast_AtkBoostTable.Get(); }
    int getStackCountValue() const { return stackCount; }

    int& getStackCount() { return stackCount; }

private:
    LightconeTable theSeriousnessOfBreakfast_DmgBoostTable;
    LightconeTable theSeriousnessOfBreakfast_AtkBoostTable;
    int stackCount = 0;
};
