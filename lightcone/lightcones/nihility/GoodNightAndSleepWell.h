#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/nihility/goodNightAndSleepWellTables/GoodNightAndSleepWellTables.h"
//@class : GoodNightAndSleepWell :
//
//@class : detail
// @@
//
//@class public
// @func : checkBuff
// @func : checkBuffEnd

class GoodNightAndSleepWell : public Lightcone {
public:
    GoodNightAndSleepWell(int r//@class : GoodNightAndSleepWell :
//
//@class : detail
// @@
//
//@class public

ank);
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