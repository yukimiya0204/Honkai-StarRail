#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/nowhereToRunTables/NowhereToRunTables.h"
class NowhereToRun : public Lightcone {
public:
    NowhereToRun(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    NowhereToRunTables mTable;
};