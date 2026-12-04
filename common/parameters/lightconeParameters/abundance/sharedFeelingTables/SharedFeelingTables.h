#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : SharedFeelingTables :
//
//@class : detail
// @@
//
//@class public
// @func : getHealingBoostTables
// @func : Get
// @func : getEPTables

class SharedFeelingTables : public lightconeTable {
public:
    SharedFeelingTables();
    ~SharedFeelingTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return sharedFeeling_HealingBoostTable.Get(); }
    float getEPTables() const { return sharedFeeling_EPTable.Get(); }

private:
    LightconeTable sharedFeeling_HealingBoostTable;
    LightconeTable sharedFeeling_EPTable;
};
