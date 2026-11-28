#include "LoopTables.h"

LoopTables::LoopTables() = default;
LoopTables::~LoopTables() = default;

void LoopTables::Inititalize(int* level)
{
    loop_DamageBoostTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
}
