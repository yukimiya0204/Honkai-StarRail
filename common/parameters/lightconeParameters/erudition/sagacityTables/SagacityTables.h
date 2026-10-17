#pragma once

#include "../../../LightconeTable.h"

class SagacityTables : public lightconeTable {
public:
    SagacityTables();
    ~SagacityTables();

    void Inititalize(int* level) override;
    float getUltAtkBoostTables() const { return Sagacity_UltAtkBoostTable.Get(); }

private:
    TrajectoryTable Sagacity_UltAtkBoostTable;
};
