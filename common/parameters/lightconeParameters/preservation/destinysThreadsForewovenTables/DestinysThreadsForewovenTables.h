#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DestinysThreadsForewovenTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEffectResTables
// @func : Get
// @func : getDmgBoostTables
// @func : getMaxDmgBoostTables
// @func : getThresholdValue
// @func : getMaxStackValue
// @func : getThreshold
// @func : getMaxStack

class DestinysThreadsForewovenTables : public lightconeTable {
public:
    DestinysThreadsForewovenTables();
    ~DestinysThreadsForewovenTables();

    void Inititalize(int* level) override;
    float getEffectResTables() const { return destinysThreadsForewoven_EffectResTable.Get(); }
    float getDmgBoostTables() const { return destinysThreadsForewoven_DmgBoostTable.Get(); }
    float getMaxDmgBoostTables() const { return destinysThreadsForewoven_MaxDmgBoostTable.Get(); }
    int getThresholdValue() const { return threshold; }
    int getMaxStackValue() const { return maxStack; }

    int& getThreshold() { return threshold; }
    int& getMaxStack() { return maxStack; }

private:
    LightconeTable destinysThreadsForewoven_EffectResTable;
    LightconeTable destinysThreadsForewoven_DmgBoostTable;
    LightconeTable destinysThreadsForewoven_MaxDmgBoostTable;
    int threshold = 100;
    int maxStack = 0;
};
