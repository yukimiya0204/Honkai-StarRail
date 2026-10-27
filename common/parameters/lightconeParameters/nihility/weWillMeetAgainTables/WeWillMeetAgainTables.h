#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class WeWillMeetAgainTables : public lightconeTable {
public:
    WeWillMeetAgainTables();
    ~WeWillMeetAgainTables();

    void Inititalize(int* level) override;
    float getAdditionalDmgRateTables() const { return WeWillMeetAgain_AdditionalDmgRateTable.Get(); }

private:
    LightconeTable WeWillMeetAgain_AdditionalDmgRateTable;
};
