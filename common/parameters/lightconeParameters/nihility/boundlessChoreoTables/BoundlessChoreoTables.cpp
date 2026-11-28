#include "BoundlessChoreoTables.h"

BoundlessChoreoTables::BoundlessChoreoTables() = default;
BoundlessChoreoTables::~BoundlessChoreoTables() = default;

void BoundlessChoreoTables::Inititalize(int* level)
{
    boundlessChoreo_CritRateBoostTable.Initialize({0.08f, 0.10f, 0.12f, 0.14f, 0.16f}, *level);
    boundlessChoreo_CritDmgBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
}
