#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/forTomorrowsJourneyTables/ForTomorrowsJourneyTables.h"
class ForTomorrowsJourney : public LightCone {
public:
    ForTomorrowsJourney(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    ForTomorrowsJourneyTables mTable;
};