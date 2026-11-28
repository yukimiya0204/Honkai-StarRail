#include "DartingArrowTables.h"

DartingArrowTables::DartingArrowTables() = default;
DartingArrowTables::~DartingArrowTables() = default;

void DartingArrowTables::Inititalize(int* level)
{
    dartingArrow_AttackBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
}
