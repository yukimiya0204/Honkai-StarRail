#pragma once

#include "../../../LightConeTable.h"

class LoopTables : public LightConeTable {
public:
    LoopTables();
    ~LoopTables();

    void Inititalize(int* level) override;
    float getDamageBoostTables() const { return Loop_DamageBoostTable.Get(); }

private:
    TrajectoryTable Loop_DamageBoostTable;
};
