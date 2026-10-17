#pragma once

#include "../../../LightconeTable.h"

class IndeliblePromiseTables : public lightconeTable {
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
