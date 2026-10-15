#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/finalVictorTables/FinalVictorTables.h"
class FinalVictor : public LightCone {
public:
    FinalVictor(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy) override;
    void onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    
    FinalVictorTables mTable;bool isCritOnAttack = false;
};