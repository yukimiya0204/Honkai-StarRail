#include "NowhereToRunTables.h"

NowhereToRunTables::NowhereToRunTables() = default;
NowhereToRunTables::~NowhereToRunTables() = default;

void NowhereToRunTables::Inititalize(int* level)
{
    NowhereToRun_AtkBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
    NowhereToRun_HealMultiplierTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
