#include "ForTomorrowsJourneyTables.h"

ForTomorrowsJourneyTables::ForTomorrowsJourneyTables() = default;
ForTomorrowsJourneyTables::~ForTomorrowsJourneyTables() = default;

void ForTomorrowsJourneyTables::Inititalize(int* level)
{
    ForTomorrowsJourney_AtkBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    ForTomorrowsJourney_DmgBoostTable.Initialize({0.18f, 0.21f, 0.24f, 0.27f, 0.30f}, *level);
}
