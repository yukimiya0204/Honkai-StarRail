#pragma once

#include "../../../LightConeTable.h"

class IndeliblePromiseTables : public LightConeTable {
public:
    IndeliblePromiseTables();
    ~IndeliblePromiseTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return IndeliblePromise_BreakEffectTable.Get(); }
    float getCritRateBoostTables() const { return IndeliblePromise_CritRateBoostTable.Get(); }

private:
    TrajectoryTable IndeliblePromise_BreakEffectTable;
    TrajectoryTable IndeliblePromise_CritRateBoostTable;
};
