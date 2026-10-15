#include "InTheNightTables.h"

InTheNightTables::InTheNightTables() = default;
InTheNightTables::~InTheNightTables() = default;

void InTheNightTables::Inititalize(int* level)
{
    InTheNight_DmgBoostTable.Initialize({0.06f, 0.07f, 0.08f, 0.09f, 0.10f}, *level);
    InTheNight_CritRateBoostTable.Initialize({0.18f, 0.21f, 0.24f, 0.27f, 0.30f}, *level);
    InTheNight_CritDmgBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
    basicAttackBoost = getDmgBoostTables();
    skillAttackBoost = getDmgBoostTables();
    ultCritDmgBoost = getCritDmgBoostTables();
}
