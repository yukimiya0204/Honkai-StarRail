#pragma once

#include "../../LightConeTable.h"
class WeWillMeetAgainTables : public LightConeTable {
public:
    WeWillMeetAgainTables();
    ~WeWillMeetAgainTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable WeWillMeetAgain_AdditionalDmgTable;
};

