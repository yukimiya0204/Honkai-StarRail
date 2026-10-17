#pragma once

#include "../../../LightconeTable.h"

class AfterTheCharmonyFallTables : public lightconeTable {
public:
    AfterTheCharmonyFallTables();
    ~AfterTheCharmonyFallTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return AfterTheCharmonyFall_BreakEffectTable.Get(); }
    float getSpdBoostTables() const { return AfterTheCharmonyFall_SpdBoostTable.Get(); }

private:
    TrajectoryTable AfterTheCharmonyFall_BreakEffectTable;
    TrajectoryTable AfterTheCharmonyFall_SpdBoostTable;
};
