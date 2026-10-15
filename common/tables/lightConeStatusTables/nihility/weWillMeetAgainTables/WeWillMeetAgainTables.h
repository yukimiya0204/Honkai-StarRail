#pragma once

#include "../../../LightConeTable.h"

class WeWillMeetAgainTables : public LightConeTable {
public:
    WeWillMeetAgainTables();
    ~WeWillMeetAgainTables();

    void Inititalize(int* level) override;
    float getAdditionalDmgRateTables() const { return WeWillMeetAgain_AdditionalDmgRateTable.Get(); }

private:
    TrajectoryTable WeWillMeetAgain_AdditionalDmgRateTable;
};
