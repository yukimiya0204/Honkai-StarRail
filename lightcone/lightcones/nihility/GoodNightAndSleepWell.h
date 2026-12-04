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
    GoodNightAndSleepWell(int rank);
    void onEquip(CharacterID characterId) override;
    void onInspectEnemy(Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
    void onDoT(Enemy* enemy, CharacterID characterId) override;
    void onDoTEnd(Enemy* enemy, CharacterID characterId) override;
private:
    
    GoodNightAndSleepWellTables mTable;void checkBuff(Enemy* enemy);
    void checkBuffEnd(Enemy* enemy);
    const int maxStack = 3;
    BuffEntry buff;
};