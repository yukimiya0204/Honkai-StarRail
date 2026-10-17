#pragma once

#include "../../../LightconeTable.h"

class ShadowedByNightTables : public lightconeTable {
public:
    ShadowedByNightTables();
    ~ShadowedByNightTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return ShadowedByNight_BreakEffectTable.Get(); }
    float getSpdBoostTables() const { return ShadowedByNight_SpdBoostTable.Get(); }

private:
    TrajectoryTable ShadowedByNight_BreakEffectTable;
    TrajectoryTable ShadowedByNight_SpdBoostTable;
};
