#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : PerfectTimingTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEffectResTables
// @func : Get
// @func : getHealingBoostTables
// @func : getLimitTables

class PerfectTimingTables : public lightconeTable {
public:
    PerfectTimingTables();
    ~PerfectTimingTables();

    void Inititalize(int* level) override;
    float getEffectResTables() const { return perfectTiming_EffectResTable.Get(); }
    float getHealingBoostTables() const { return perfectTiming_HealingBoostTable.Get(); }
    float getLimitTables() const { return perfectTiming_LimitTable.Get(); }

private:
    LightconeTable perfectTiming_EffectResTable;
    LightconeTable perfectTiming_HealingBoostTable;
    LightconeTable perfectTiming_LimitTable;
};
