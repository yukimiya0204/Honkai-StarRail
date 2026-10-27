#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class IndeliblePromiseTables : public lightconeTable {
public:
    IndeliblePromiseTables();
    ~IndeliblePromiseTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return IndeliblePromise_BreakEffectTable.Get(); }
    float getCritRateBoostTables() const { return IndeliblePromise_CritRateBoostTable.Get(); }

private:
    LightconeTable IndeliblePromise_BreakEffectTable;
    LightconeTable IndeliblePromise_CritRateBoostTable;
};
