#pragma once

#include "../../../LightConeTable.h"

class SagacityTables : public LightConeTable {
public:
    SagacityTables();
    ~SagacityTables();

    void Inititalize(int* level) override;
    float getUltAtkBoostTables() const { return Sagacity_UltAtkBoostTable.Get(); }

private:
    TrajectoryTable Sagacity_UltAtkBoostTable;
};
