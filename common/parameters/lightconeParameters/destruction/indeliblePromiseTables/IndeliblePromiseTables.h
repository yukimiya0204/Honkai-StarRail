#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : IndeliblePromiseTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBreakEffectTables
// @func : Get
// @func : getCritRateBoostTables

class IndeliblePromiseTables : public lightconeTable {
public:
    IndeliblePromiseTables();
    ~IndeliblePromiseTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return indeliblePromise_BreakEffectTable.Get(); }
    float getCritRateBoostTables() const { return indeliblePromise_CritRateBoostTable.Get(); }

private:
    LightconeTable indeliblePromise_BreakEffectTable;
    LightconeTable indeliblePromise_CritRateBoostTable;
};
