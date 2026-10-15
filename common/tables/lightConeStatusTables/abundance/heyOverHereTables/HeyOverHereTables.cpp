#include "HeyOverHereTables.h"

HeyOverHereTables::HeyOverHereTables() = default;
HeyOverHereTables::~HeyOverHereTables() = default;

void HeyOverHereTables::Inititalize(int* level)
{
    HeyOverHere_HpRateTable.Initialize({0.08f, 0.09f, 0.10f, 0.11f, 0.12f}, *level);
    HeyOverHere_HealingBoostTable.Initialize({0.16f, 0.19f, 0.22f, 0.25f, 0.28f}, *level);
}
