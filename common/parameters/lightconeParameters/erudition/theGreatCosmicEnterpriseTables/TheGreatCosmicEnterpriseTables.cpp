#include "TheGreatCosmicEnterpriseTables.h"

TheGreatCosmicEnterpriseTables::TheGreatCosmicEnterpriseTables() = default;
TheGreatCosmicEnterpriseTables::~TheGreatCosmicEnterpriseTables() = default;

void TheGreatCosmicEnterpriseTables::Inititalize(int* level)
{
    theGreatCosmicEnterprise_AtkBoostTable.Initialize({0.08f, 0.10f, 0.12f, 0.14f, 0.16f}, *level);
    theGreatCosmicEnterprise_AllDmgBoostTable.Initialize({0.04f, 0.05f, 0.06f, 0.07f, 0.08f}, *level);
}
