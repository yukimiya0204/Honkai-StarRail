#pragma once

#include "../../../LightconeTable.h"

class LoopTables : public lightconeTable {
public:
    LoopTables();
    ~LoopTables();

    void Inititalize(int* level) override;
    float getDamageBoostTables() const { return Loop_DamageBoostTable.Get(); }

private:
    TrajectoryTable Loop_DamageBoostTable;
};
