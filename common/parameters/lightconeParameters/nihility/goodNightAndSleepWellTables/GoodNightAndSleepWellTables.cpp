#include "GoodNightAndSleepWellTables.h"

GoodNightAndSleepWellTables::GoodNightAndSleepWellTables() = default;
GoodNightAndSleepWellTables::~GoodNightAndSleepWellTables() = default;

void GoodNightAndSleepWellTables::Inititalize(int* level)
{
    GoodNightAndSleepWell_DmgBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
