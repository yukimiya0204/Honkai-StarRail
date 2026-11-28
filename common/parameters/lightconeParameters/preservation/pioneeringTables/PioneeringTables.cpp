#include "PioneeringTables.h"

PioneeringTables::PioneeringTables() = default;
PioneeringTables::~PioneeringTables() = default;

void PioneeringTables::Inititalize(int* level)
{
    pioneering_HpHealRateTable.Initialize({0.10f, 0.15f, 0.20f, 0.25f, 0.30f}, *level);
}
