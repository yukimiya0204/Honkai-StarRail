#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class PerfectTimingTables : public lightconeTable {
public:
    PerfectTimingTables();
    ~PerfectTimingTables();

    void Inititalize(int* level) override;
    float getEffectResTables() const { return PerfectTiming_EffectResTable.Get(); }
    float getHealingBoostTables() const { return PerfectTiming_HealingBoostTable.Get(); }
    float getLimitTables() const { return PerfectTiming_LimitTable.Get(); }

private:
    LightconeTable PerfectTiming_EffectResTable;
    LightconeTable PerfectTiming_HealingBoostTable;
    LightconeTable PerfectTiming_LimitTable;
};
