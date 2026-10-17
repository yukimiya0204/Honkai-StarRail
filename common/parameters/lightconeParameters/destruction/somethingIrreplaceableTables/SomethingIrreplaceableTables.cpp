#include "SomethingIrreplaceableTables.h"

SomethingIrreplaceableTables::SomethingIrreplaceableTables() = default;
SomethingIrreplaceableTables::~SomethingIrreplaceableTables() = default;

void SomethingIrreplaceableTables::Inititalize(int* level)
{
    SomethingIrreplaceable_AttackBoostTable.Initialize({0.24, 0.28, 0.32, 0.36, 0.40}, *level);
    SomethingIrreplaceable_HpBoostTable.Initialize({0.08, 0.09, 0.10, 0.11, 0.12}, *level);
    SomethingIrreplaceable_DmgBoostTable.Initialize({0.24, 0.28, 0.32, 0.36, 0.40}, *level);
    AttackBoost = getAttackBoostTables();
    DmgBoost = getDmgBoostTables();
    HpHeal = getHpBoostTables();
}
