#pragma once

#include "../../../LightConeTable.h"

class ResolutionShinesAsPearlsOfSweatTables : public LightConeTable {
public:
    ResolutionShinesAsPearlsOfSweatTables();
    ~ResolutionShinesAsPearlsOfSweatTables();

    void Inititalize(int* level) override;
    float getDefDownBoostTables() const { return ResolutionShinesAsPearlsOfSweat_DefDownBoostTable.Get(); }
    float getBaseRateTables() const { return ResolutionShinesAsPearlsOfSweat_BaseRateTable.Get(); }

private:
    TrajectoryTable ResolutionShinesAsPearlsOfSweat_DefDownBoostTable;
    TrajectoryTable ResolutionShinesAsPearlsOfSweat_BaseRateTable;
};
