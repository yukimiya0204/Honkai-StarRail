#include "ADreamScentedInWheatTables.h"

ADreamScentedInWheatTables::ADreamScentedInWheatTables() = default;
ADreamScentedInWheatTables::~ADreamScentedInWheatTables() = default;

void ADreamScentedInWheatTables::Inititalize(int* level)
{
    ADreamScentedInWheat_CritRateBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
    ADreamScentedInWheat_UltAndFollowUpBoostTable.Initialize({0.24f, 0.28f, 0.32f, 0.36f, 0.40f}, *level);
}
