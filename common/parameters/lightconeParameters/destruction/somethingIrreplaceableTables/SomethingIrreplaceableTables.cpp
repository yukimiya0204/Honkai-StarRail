#include "SomethingIrreplaceableTables.h"

SomethingIrreplaceableTables::SomethingIrreplaceableTables() = default;
SomethingIrreplaceableTables::~SomethingIrreplaceableTables() = default;

void SomethingIrreplaceableTables::Inititalize(int* level)
{
    somethingIrreplaceable_AttackBoostTable.Initialize({0.24, 0.28, 0.32, 0.36, 0.40}, *level);
    somethingIrreplaceable_HpBoostTable.Initialize({0.08, 0.09, 0.10, 0.11, 0.12}, *level);
    somethingIrreplaceable_DmgBoostTable.Initialize({0.24, 0.28, 0.32, 0.36, 0.40}, *level);
}
