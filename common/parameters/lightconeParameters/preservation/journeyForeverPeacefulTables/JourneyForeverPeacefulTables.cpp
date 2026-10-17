#include "JourneyForeverPeacefulTables.h"

JourneyForeverPeacefulTables::JourneyForeverPeacefulTables() = default;
JourneyForeverPeacefulTables::~JourneyForeverPeacefulTables() = default;

void JourneyForeverPeacefulTables::Inititalize(int* level)
{
    JourneyForeverPeaceful_ShieldBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
    JourneyForeverPeaceful_DmgBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
}
