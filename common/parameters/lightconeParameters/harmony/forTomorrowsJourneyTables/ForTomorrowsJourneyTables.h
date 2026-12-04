#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ForTomorrowsJourneyTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getDmgBoostTables

class ForTomorrowsJourneyTables : public lightconeTable {
public:
    ForTomorrowsJourneyTables();
    ~ForTomorrowsJourneyTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return forTomorrowsJourney_AtkBoostTable.Get(); }
    float getDmgBoostTables() const { return forTomorrowsJourney_DmgBoostTable.Get(); }

private:
    LightconeTable forTomorrowsJourney_AtkBoostTable;
    LightconeTable forTomorrowsJourney_DmgBoostTable;
};
