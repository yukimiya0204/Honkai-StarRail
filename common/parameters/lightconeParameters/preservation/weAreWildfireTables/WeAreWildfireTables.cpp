#include "WeAreWildfireTables.h"

WeAreWildfireTables::WeAreWildfireTables() = default;
WeAreWildfireTables::~WeAreWildfireTables() = default;

void WeAreWildfireTables::Inititalize(int* level)
{
    weAreWildfire_HealRateTable.Initialize({0.30f, 0.35f, 0.40f, 0.45f, 0.50f}, *level);
    weAreWildfire_MigrationRateTable.Initialize({0.08f, 0.10f, 0.12f, 0.14f, 0.16f}, *level);
}
