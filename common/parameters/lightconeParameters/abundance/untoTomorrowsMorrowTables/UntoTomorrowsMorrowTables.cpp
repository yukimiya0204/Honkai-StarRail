#include "UntoTomorrowsMorrowTables.h"

UntoTomorrowsMorrowTables::UntoTomorrowsMorrowTables() = default;
UntoTomorrowsMorrowTables::~UntoTomorrowsMorrowTables() = default;

void UntoTomorrowsMorrowTables::Inititalize(int* level)
{
    untoTomorrowsMorrow_HealingBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
    untoTomorrowsMorrow_DmgBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
}
