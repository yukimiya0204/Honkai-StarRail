#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/geniusesReposeTables/GeniusesReposeTables.h"
class GeniusesRepose : public LightCone {
public:
    GeniusesRepose(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    GeniusesReposeTables mTable;
};