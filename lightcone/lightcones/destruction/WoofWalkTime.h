#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/woofWalkTimeTables/WoofWalkTimeTables.h"
//@class : WoofWalkTime :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class WoofWalkTime : public Lightcone {
public:
    WoofWalkTime(int rank);
    void onEquip(CharacterID characterId) override;
    void onInspectEnemy(Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
    void onDoT(Enemy* enemy, CharacterID characterId) override;
    void onDoTEnd(Enemy* enemy, CharacterID characterId) override;
private:
    
    WoofWalkTimeTables mTable;BuffEntry dmgAllBuff;
    bool isDmgBuffActive;
};