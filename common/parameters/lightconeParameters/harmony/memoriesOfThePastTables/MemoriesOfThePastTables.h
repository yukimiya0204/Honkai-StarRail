#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class MemoriesOfThePastTables : public lightconeTable {
public:
    MemoriesOfThePastTables();
    ~MemoriesOfThePastTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return MemoriesOfThePast_BreakEffectTable.Get(); }
    float getEPTables() const { return MemoriesOfThePast_EPTable.Get(); }

private:
    LightconeTable MemoriesOfThePast_BreakEffectTable;
    LightconeTable MemoriesOfThePast_EPTable;
};
