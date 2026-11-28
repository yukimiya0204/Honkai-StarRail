#include "TodayIsAnotherPeacefulDayTables.h"

TodayIsAnotherPeacefulDayTables::TodayIsAnotherPeacefulDayTables() = default;
TodayIsAnotherPeacefulDayTables::~TodayIsAnotherPeacefulDayTables() = default;

void TodayIsAnotherPeacefulDayTables::Inititalize(int* level)
{
    todayIsAnotherPeacefulDay_DamagePerEnergyTable.Initialize({0.0020f, 0.0025f, 0.0030f, 0.0035f, 0.0040f}, *level);
}
