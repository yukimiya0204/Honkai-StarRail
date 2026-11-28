#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class VoidTables : public lightconeTable {
public:
    VoidTables();
    ~VoidTables();

    void Inititalize(int* level) override;
    float getEffectHitRateTables() const { return void_EffectHitRateTable.Get(); }

private:
    LightconeTable void_EffectHitRateTable;
};
