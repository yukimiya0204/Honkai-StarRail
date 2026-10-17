#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/geniusesReposeTables/GeniusesReposeTables.h"
class GeniusesRepose : public lightcone {
public:
    GeniusesRepose(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    GeniusesReposeTables mTable;
};