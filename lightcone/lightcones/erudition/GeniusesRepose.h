#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/geniusesReposeTables/GeniusesReposeTables.h"
class GeniusesRepose : public LightCone {
public:
    GeniusesRepose(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    GeniusesReposeTables mTable;
};