#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/nihility/goodNightAndSleepWellTables/GoodNightAndSleepWellTables.h"
class GoodNightAndSleepWell : public LightCone {
public:
    GoodNightAndSleepWell(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
    void onDoT(BattleContext& ctx, Enemy* enemy) override;
    void onDoTEnd(BattleContext& ctx, Enemy* enemy) override;
private:
    
    GoodNightAndSleepWellTables mTable;void checkBuff(BattleContext& ctx, Enemy* enemy);
    void checkBuffEnd(BattleContext& ctx, Enemy* enemy);
    const int maxStack = 3;
    BuffEntry buff;
};