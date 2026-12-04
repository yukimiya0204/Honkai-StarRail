#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/nihility/fermataTables/FermataTables.h"
//@class : Fermata :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : checkBuff
// @func : checkBuffEnd

class Fermata : public Lightcone {
public:
    Fermata(int rank);
    void onEquip(CharacterID characterId) override;
    void onInspectEnemy(Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
    void onDoT(Enemy* enemy, CharacterID characterId) override;
    void onDoTEnd(Enemy* enemy, CharacterID characterId) override;
private:
    
    FermataTables mTable;void checkBuff(Enemy* enemy);
    void checkBuffEnd(Enemy* enemy);
    BuffEntry buff;
    bool isActivated = false;
};