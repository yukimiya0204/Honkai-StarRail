#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/afterTheCharmonyFallTables/AfterTheCharmonyFallTables.h"
class AfterTheCharmonyFall : public LightCone {
public:
    AfterTheCharmonyFall(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    AfterTheCharmonyFallTables mTable;
};