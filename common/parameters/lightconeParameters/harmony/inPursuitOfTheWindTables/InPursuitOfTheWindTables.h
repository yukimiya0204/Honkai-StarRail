#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : InPursuitOfTheWindTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBreakEffectBoostTables
// @func : Get

class InPursuitOfTheWindTables : public lightconeTable {
public:
    InPursuitOfTheWindTables();
    ~InPursuitOfTheWindTables();

    void Inititalize(int* level) override;
    float getBreakEffectBoostTables() const { return inPursuitOfTheWind_BreakEffectBoostTable.Get(); }

private:
    LightconeTable inPursuitOfTheWind_BreakEffectBoostTable;
};
