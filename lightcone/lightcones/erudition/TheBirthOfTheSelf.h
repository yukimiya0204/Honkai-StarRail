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
    void onEquip(CharacterID characterId) override;
    void onWarmerInspectEnemy(Enemy* enemy, CharacterID characterId) override;
    void onWarmerInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
private:
    
    TheBirthOfTheSelfTables mTable;bool isActivated;
};