#include "RiverFlowsInSpringTables.h"

RiverFlowsInSpringTables::RiverFlowsInSpringTables() = default;
RiverFlowsInSpringTables::~RiverFlowsInSpringTables() = default;

void RiverFlowsInSpringTables::Inititalize(int* level)
{
    RiverFlowsInSpring_SpdBoostTable.Initialize({0.08f, 0.09f, 0.10f, 0.11f, 0.12f}, *level);
    RiverFlowsInSpring_DmgBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
