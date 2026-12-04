#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : MemoriesOfThePastTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBreakEffectTables
// @func : Get
// @func : getEPTables

class MemoriesOfThePastTables : public lightconeTable {
public:
    MemoriesOfThePastTables();
    ~MemoriesOfThePastTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return memoriesOfThePast_BreakEffectTable.Get(); }
    float getEPTables() const { return memoriesOfThePast_EPTable.Get(); }

private:
    LightconeTable memoriesOfThePast_BreakEffectTable;
    LightconeTable memoriesOfThePast_EPTable;
};
