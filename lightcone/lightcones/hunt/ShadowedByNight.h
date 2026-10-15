#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/shadowedByNightTables/ShadowedByNightTables.h"
class ShadowedByNight : public LightCone {
public:
    ShadowedByNight(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
    void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    
    ShadowedByNightTables mTable;void grantSpdBoost(BattleContext& ctx);
    bool isActivated = false;
};