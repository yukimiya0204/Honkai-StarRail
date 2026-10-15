#pragma once

#include "../../../LightConeTable.h"

class PerfectTimingTables : public LightConeTable {
public:
    PerfectTimingTables();
    ~PerfectTimingTables();

    void Inititalize(int* level) override;
    float getEffectResTables() const { return PerfectTiming_EffectResTable.Get(); }
    float getHealingBoostTables() const { return PerfectTiming_HealingBoostTable.Get(); }
    float getLimitTables() const { return PerfectTiming_LimitTable.Get(); }

private:
    TrajectoryTable PerfectTiming_EffectResTable;
    TrajectoryTable PerfectTiming_HealingBoostTable;
    TrajectoryTable PerfectTiming_LimitTable;
};
