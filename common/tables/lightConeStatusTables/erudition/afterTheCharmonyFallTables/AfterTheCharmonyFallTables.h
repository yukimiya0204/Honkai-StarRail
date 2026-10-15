#pragma once

#include "../../../LightConeTable.h"

class AfterTheCharmonyFallTables : public LightConeTable {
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
