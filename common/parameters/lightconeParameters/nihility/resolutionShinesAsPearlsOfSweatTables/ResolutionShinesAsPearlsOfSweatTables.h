#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ResolutionShinesAsPearlsOfSweatTables : public lightconeTable {
public:
    ResolutionShinesAsPearlsOfSweatTables();
    ~ResolutionShinesAsPearlsOfSweatTables();

    void Inititalize(int* level) override;
    float getDefDownBoostTables() const { return ResolutionShinesAsPearlsOfSweat_DefDownBoostTable.Get(); }
    float getBaseRateTables() const { return ResolutionShinesAsPearlsOfSweat_BaseRateTable.Get(); }

private:
    LightconeTable ResolutionShinesAsPearlsOfSweat_DefDownBoostTable;
    LightconeTable ResolutionShinesAsPearlsOfSweat_BaseRateTable;
};
