#include "PerfectTimingTables.h"

PerfectTimingTables::PerfectTimingTables() = default;
PerfectTimingTables::~PerfectTimingTables() = default;

void PerfectTimingTables::Inititalize(int* level)
{
    perfectTiming_EffectResTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    perfectTiming_HealingBoostTable.Initialize({0.33f, 0.36f, 0.39f, 0.42f, 0.45f}, *level);
    perfectTiming_LimitTable.Initialize({0.15f, 0.18f, 0.21f, 0.24f, 0.27f}, *level);
}
