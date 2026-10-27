#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ShadowedByNightTables : public lightconeTable {
public:
    ShadowedByNightTables();
    ~ShadowedByNightTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return ShadowedByNight_BreakEffectTable.Get(); }
    float getSpdBoostTables() const { return ShadowedByNight_SpdBoostTable.Get(); }

private:
    LightconeTable ShadowedByNight_BreakEffectTable;
    LightconeTable ShadowedByNight_SpdBoostTable;
};
