#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/returnToDarknessTables/ReturnToDarknessTables.h"
class ReturnToDarkness : public LightCone {
public:
    ReturnToDarkness(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    
    ReturnToDarknessTables mTable;bool wasActivated;
};