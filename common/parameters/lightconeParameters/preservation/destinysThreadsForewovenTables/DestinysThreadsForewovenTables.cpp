#include "DestinysThreadsForewovenTables.h"

DestinysThreadsForewovenTables::DestinysThreadsForewovenTables() = default;
DestinysThreadsForewovenTables::~DestinysThreadsForewovenTables() = default;

void DestinysThreadsForewovenTables::Inititalize(int* level)
{
    destinysThreadsForewoven_EffectResTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
    destinysThreadsForewoven_DmgBoostTable.Initialize({0.008f, 0.009f, 0.010f, 0.011f, 0.012f}, *level);
    destinysThreadsForewoven_MaxDmgBoostTable.Initialize({0.32f, 0.36f, 0.40f, 0.44f, 0.48f}, *level);
    maxStack = static_cast<int>(getMaxDmgBoostTables() / getDmgBoostTables());
}
