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
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    ForTomorrowsJourneyTables mTable;
};