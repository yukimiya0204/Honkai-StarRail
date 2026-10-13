#pragma once

#include "../../LightConeTable.h"
class ResolutionShinesAsPearlsOfSweatTables : public LightConeTable {
public:
    ResolutionShinesAsPearlsOfSweatTables();
    ~ResolutionShinesAsPearlsOfSweatTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable ResolutionShinesAsPearlsOfSweat_DefDownBoostTable;
    TrajectoryTable ResolutionShinesAsPearlsOfSweat_BaseRateTable;
};

