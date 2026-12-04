#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : VoidTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEffectHitRateTables
// @func : Get

class VoidTables : public lightconeTable {
public:
    VoidTables();
    ~VoidTables();

    void Inititalize(int* level) override;
    float getEffectHitRateTables() const { return void_EffectHitRateTable.Get(); }

private:
    LightconeTable void_EffectHitRateTable;
};
