#pragma once

#include "../../../LightConeTable.h"
class DreamMontageTables : public LightConeTable {
public:
    DreamsMontageTables();
    ~DreamsMontageTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable DreamMontage_SpdRateTable;
    TrajectoryTable DreamMontage_EPTable;

    int AbleCount = 2;
};

