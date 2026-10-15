#include "DefenseTables.h"

DefenseTables::DefenseTables() = default;
DefenseTables::~DefenseTables() = default;

void DefenseTables::Inititalize(int* level)
{
    Defense_HpHealRateTable.Initialize({0.10f, 0.15f, 0.20f, 0.25f, 0.30f}, *level);
}
