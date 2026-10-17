#pragma once

#include "../../../LightconeTable.h"

class ForTomorrowsJourneyTables : public lightconeTable {
public:
    ForTomorrowsJourneyTables();
    ~ForTomorrowsJourneyTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return ForTomorrowsJourney_AtkBoostTable.Get(); }
    float getDmgBoostTables() const { return ForTomorrowsJourney_DmgBoostTable.Get(); }

private:
    TrajectoryTable ForTomorrowsJourney_AtkBoostTable;
    TrajectoryTable ForTomorrowsJourney_DmgBoostTable;
};
