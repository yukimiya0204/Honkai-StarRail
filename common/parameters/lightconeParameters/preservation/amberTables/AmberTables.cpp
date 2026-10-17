#include "AmberTables.h"

AmberTables::AmberTables() = default;
AmberTables::~AmberTables() = default;

void AmberTables::Inititalize(int* level)
{
    Amber_DefBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
}
