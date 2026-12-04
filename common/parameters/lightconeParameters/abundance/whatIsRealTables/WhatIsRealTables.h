#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : WhatIsRealTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBreakEffectTables
// @func : Get
// @func : getHealRateTables
// @func : getHealValue

class WhatIsRealTables : public lightconeTable {
public:
    WhatIsRealTables();
    ~WhatIsRealTables();

    void Inititalize(int* level) override;
    float getBreakEffectTables() const { return whatIsReal_BreakEffectTable.Get(); }
    float getHealRateTables() const { return whatIsReal_HealRateTable.Get(); }
    float getHealValue() const { return healValue; }

private:
    LightconeTable whatIsReal_BreakEffectTable;
    LightconeTable whatIsReal_HealRateTable;
    float healValue = 800.0f;
};
