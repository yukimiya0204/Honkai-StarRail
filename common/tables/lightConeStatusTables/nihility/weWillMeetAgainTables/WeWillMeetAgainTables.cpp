#include "WeWillMeetAgainTables.h"

WeWillMeetAgainTables::WeWillMeetAgainTables() {
}

WeWillMeetAgainTables::~WeWillMeetAgainTables() {
}

void WeWillMeetAgainTables::Inititalize(int* level) {
    WeWillMeetAgain_AdditionalDmgTable.Initialize({0.48f, 0.60f, 0.72f, 0.84f, 0.96f}, *level);
}