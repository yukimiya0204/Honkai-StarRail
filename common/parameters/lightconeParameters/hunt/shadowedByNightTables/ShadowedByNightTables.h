#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ShadowedByNightTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBreakEffectTables
// @func : Get
// @func : getSpdBoostTables

class ShadowedByNightTables : public lightconeTable {
public:
    ShadowedByNightTables();
    ~ShadowedByNightTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return shadowedByNight_BreakEffectTable.Get(); }
    float getSpdBoostTables() const { return shadowedByNight_SpdBoostTable.Get(); }

private:
    LightconeTable shadowedByNight_BreakEffectTable;
    LightconeTable shadowedByNight_SpdBoostTable;
};
