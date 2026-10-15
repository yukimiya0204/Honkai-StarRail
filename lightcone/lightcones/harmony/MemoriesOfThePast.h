#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/harmony/memoriesOfThePastTables/MemoriesOfThePastTables.h"
class MemoriesOfThePast : public LightCone {
public:
    MemoriesOfThePast(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    
    MemoriesOfThePastTables mTable;bool available = true;
};