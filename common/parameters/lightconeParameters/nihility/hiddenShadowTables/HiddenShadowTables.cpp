#include "HiddenShadowTables.h"

HiddenShadowTables::HiddenShadowTables() = default;
HiddenShadowTables::~HiddenShadowTables() = default;

void HiddenShadowTables::Inititalize(int* level)
{
    HiddenShadow_BasicAttackBoostTable.Initialize({0.60f, 0.75f, 0.90f, 1.05f, 1.20f}, *level);
}
