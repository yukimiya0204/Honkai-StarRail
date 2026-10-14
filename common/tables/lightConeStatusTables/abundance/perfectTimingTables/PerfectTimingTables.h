#pragma once

#include "../../../LightConeTable.h"
class PerfectTimingTables : public LightConeTable {
public:
    PerfectTimingTables();
    ~PerfectTimingTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable PerfectTiming_EffectResTable;
    TrajectoryTable PerfectTiming_HealingBoostTable;
    TrajectoryTable PerfectTiming_LimitTable;
};

