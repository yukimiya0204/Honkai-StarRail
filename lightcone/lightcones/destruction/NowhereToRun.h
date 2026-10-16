#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/destruction/nowhereToRunTables/NowhereToRunTables.h"
class NowhereToRun : public LightCone {
public:
    NowhereToRun(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    NowhereToRunTables mTable;
};