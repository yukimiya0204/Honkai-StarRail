#pragma once

#include "../../../LightConeTable.h"

class VoidTables : public LightConeTable {
public:
    VoidTables();
    ~VoidTables();

    void Inititalize(int* level) override;
    float getEffectHitRateTables() const { return Void_EffectHitRateTable.Get(); }

private:
    TrajectoryTable Void_EffectHitRateTable;
};
