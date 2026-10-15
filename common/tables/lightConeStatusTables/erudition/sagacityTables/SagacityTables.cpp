#include "SagacityTables.h"

SagacityTables::SagacityTables() = default;
SagacityTables::~SagacityTables() = default;

void SagacityTables::Inititalize(int* level)
{
    Sagacity_UltAtkBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
}
