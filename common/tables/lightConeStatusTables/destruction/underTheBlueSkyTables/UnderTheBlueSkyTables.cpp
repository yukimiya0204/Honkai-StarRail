#include "UnderTheBlueSkyTables.h"

UnderTheBlueSkyTables::UnderTheBlueSkyTables() = default;
UnderTheBlueSkyTables::~UnderTheBlueSkyTables() = default;

void UnderTheBlueSkyTables::Inititalize(int* level)
{
    UnderTheBlueSky_AtkBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    UnderTheBlueSky_CritRateBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
}
