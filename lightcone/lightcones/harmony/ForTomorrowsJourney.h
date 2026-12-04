#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/forTomorrowsJourneyTables/ForTomorrowsJourneyTables.h"
//@class : ForTomorrowsJourney :
//
//@class : detail
// @@
//
//@class public

class ForTomorrowsJourney : public Lightcone {
public:
    ForTomorrowsJourney(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    ForTomorrowsJourneyTables mTable;
};