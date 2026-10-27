#include "NightOnTheMilkyWayTables.h"

NightOnTheMilkyWayTables::NightOnTheMilkyWayTables() = default;
NightOnTheMilkyWayTables::~NightOnTheMilkyWayTables() = default;

void NightOnTheMilkyWayTables::Inititalize(int* level)
{
    NightOnTheMilkyWay_DmgBoostTable.Initialize({0.30f, 0.35f, 0.40f, 0.45f, 0.50f}, *level);
    NightOnTheMilkyWay_AttackBoostTable.Initialize({0.09f, 0.105f, 0.12f, 0.135f, 0.15f}, *level);
    attackBoost = getAttackBoostTables();
    dmgBoost = getDmgBoostTables();
}
