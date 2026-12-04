#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/erudition/theBirthOfTheSelfTables/TheBirthOfTheSelfTables.h"
//@class : TheBirthOfTheSelf :
//
//@class : detail
// @@
//
//@class public

class TheBirthOfTheSelf : public Lightcone {
public:
    TheBirthOfTheSelf(int rank);
    void//@class : TheBirthOfTheSelf :
//
//@class : detail
// @@
//
//@class public

 onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    TheBirthOfTheSelfTables mTable;bool isActivated;
};