#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/nihility/goodNightAndSleepWellTables/GoodNightAndSleepWellTables.h"
class GoodNightAndSleepWell : public LightCone {
public:
    GoodNightAndSleepWell(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onDoT(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onDoTEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    GoodNightAndSleepWellTables mTable;void checkBuff(BattleContext& ctx, Enemy* enemy);
    void checkBuffEnd(BattleContext& ctx, Enemy* enemy);
    const int maxStack = 3;
    BuffEntry buff;
};