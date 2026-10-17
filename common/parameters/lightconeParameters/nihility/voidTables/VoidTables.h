#pragma once

#include "../../../LightconeTable.h"

class VoidTables : public lightconeTable {
public:
    VoidTables();
    ~VoidTables();

    void Inititalize(int* level) override;
    float getEffectHitRateTables() const { return Void_EffectHitRateTable.Get(); }

private:
    TrajectoryTable Void_EffectHitRateTable;
};
