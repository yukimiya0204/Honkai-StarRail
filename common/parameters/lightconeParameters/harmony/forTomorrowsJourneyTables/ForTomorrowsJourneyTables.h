#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ForTomorrowsJourneyTables : public lightconeTable {
public:
    ForTomorrowsJourneyTables();
    ~ForTomorrowsJourneyTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return ForTomorrowsJourney_AtkBoostTable.Get(); }
    float getDmgBoostTables() const { return ForTomorrowsJourney_DmgBoostTable.Get(); }

private:
    LightconeTable ForTomorrowsJourney_AtkBoostTable;
    LightconeTable ForTomorrowsJourney_DmgBoostTable;
};
