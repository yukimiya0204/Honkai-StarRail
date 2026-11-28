#include "LandausChoiceTables.h"

LandausChoiceTables::LandausChoiceTables() = default;
LandausChoiceTables::~LandausChoiceTables() = default;

void LandausChoiceTables::Inititalize(int* level)
{
    landausChoice_AggroAndMigrationBoostTable.Initialize({0.16f, 0.18f, 0.20f, 0.22f, 0.24f}, *level);
}
