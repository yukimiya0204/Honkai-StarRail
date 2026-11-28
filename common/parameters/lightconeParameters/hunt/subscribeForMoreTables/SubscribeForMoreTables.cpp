#include "SubscribeForMoreTables.h"

SubscribeForMoreTables::SubscribeForMoreTables() = default;
SubscribeForMoreTables::~SubscribeForMoreTables() = default;

void SubscribeForMoreTables::Inititalize(int* level)
{
    subscribeForMore_DmgBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
}
