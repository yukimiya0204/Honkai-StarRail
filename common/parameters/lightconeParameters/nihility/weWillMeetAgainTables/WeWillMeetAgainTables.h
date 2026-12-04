#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : WeWillMeetAgainTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAdditionalDmgRateTables
// @func : Get

class WeWillMeetAgainTables : public lightconeTable {
public:
    WeWillMeetAgainTables();
    ~WeWillMeetAgainTables();

    void Inititalize(int* level) override;
    float getAdditionalDmgRateTables() const { return weWillMeetAgain_AdditionalDmgRateTable.Get(); }

private:
    LightconeTable weWillMeetAgain_AdditionalDmgRateTable;
};
