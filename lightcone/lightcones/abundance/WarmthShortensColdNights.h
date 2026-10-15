#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/abundance/warmthShortensColdNightsTables/WarmthShortensColdNightsTables.h"
class WarmthShortensColdNights : public LightCone {
public:
    WarmthShortensColdNights(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    
    WarmthShortensColdNightsTables mTable;void  healMember(BattleContext& ctx);
};