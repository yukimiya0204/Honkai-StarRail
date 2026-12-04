#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ResolutionShinesAsPearlsOfSweatTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDefDownBoostTables
// @func : Get
// @func : getBaseRateTables

class ResolutionShinesAsPearlsOfSweatTables : public lightconeTable {
public:
    ResolutionShinesAsPearlsOfSweatTables();
    ~ResolutionShinesAsPearlsOfSweatTables();

    void Inititalize(int* level) override;
    float getDefDownBoostTables() const { return resolutionShinesAsPearlsOfSweat_DefDownBoostTable.Get(); }
    float getBaseRateTables() const { return resolutionShinesAsPearlsOfSweat_BaseRateTable.Get(); }

private:
    LightconeTable resolutionShinesAsPearlsOfSweat_DefDownBoostTable;
    LightconeTable resolutionShinesAsPearlsOfSweat_BaseRateTable;
};
