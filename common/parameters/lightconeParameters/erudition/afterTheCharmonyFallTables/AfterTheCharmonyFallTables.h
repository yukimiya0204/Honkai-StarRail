#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class AfterTheCharmonyFallTables : public lightconeTable {
public:
    AfterTheCharmonyFallTables();
    ~AfterTheCharmonyFallTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return AfterTheCharmonyFall_BreakEffectTable.Get(); }
    float getSpdBoostTables() const { return AfterTheCharmonyFall_SpdBoostTable.Get(); }

private:
    LightconeTable AfterTheCharmonyFall_BreakEffectTable;
    LightconeTable AfterTheCharmonyFall_SpdBoostTable;
};
