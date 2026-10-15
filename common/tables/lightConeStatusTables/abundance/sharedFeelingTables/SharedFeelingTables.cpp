#include "SharedFeelingTables.h"

SharedFeelingTables::SharedFeelingTables() = default;
SharedFeelingTables::~SharedFeelingTables() = default;

void SharedFeelingTables::Inititalize(int* level)
{
    SharedFeeling_HealingBoostTable.Initialize({0.10f, 0.125f, 0.15f, 0.175f, 0.20f}, *level);
    SharedFeeling_EPTable.Initialize({2.0f, 2.5f, 3.0f, 3.5f, 4.0f}, *level);
}
