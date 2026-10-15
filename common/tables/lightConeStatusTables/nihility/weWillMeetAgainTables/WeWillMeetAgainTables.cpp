#include "WeWillMeetAgainTables.h"

WeWillMeetAgainTables::WeWillMeetAgainTables() = default;
WeWillMeetAgainTables::~WeWillMeetAgainTables() = default;

void WeWillMeetAgainTables::Inititalize(int* level)
{
    WeWillMeetAgain_AdditionalDmgRateTable.Initialize({0.48f, 0.60f, 0.72f, 0.84f, 0.96f}, *level);
}
