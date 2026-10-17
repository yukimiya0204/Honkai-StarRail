#include "ReturnToDarknessTables.h"

ReturnToDarknessTables::ReturnToDarknessTables() = default;
ReturnToDarknessTables::~ReturnToDarknessTables() = default;

void ReturnToDarknessTables::Inititalize(int* level)
{
    ReturnToDarkness_CritRateBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
    ReturnToDarkness_BaseRateTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
}
