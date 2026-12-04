#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : AfterTheCharmonyFallTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBreakEffectTables
// @func : Get
// @func : getSpdBoostTables

class AfterTheCharmonyFallTables : public lightconeTable {
public:
    AfterTheCharmonyFallTables();
    ~AfterTheCharmonyFallTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return afterTheCharmonyFall_BreakEffectTable.Get(); }
    float getSpdBoostTables() const { return afterTheCharmonyFall_SpdBoostTable.Get(); }

private:
    LightconeTable afterTheCharmonyFall_BreakEffectTable;
    LightconeTable afterTheCharmonyFall_SpdBoostTable;
};
