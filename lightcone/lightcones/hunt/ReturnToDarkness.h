#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/hunt/returnToDarknessTables/ReturnToDarknessTables.h"
//@class : ReturnToDarkness :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class ReturnToDarkness : public Lightcone {
public:
    ReturnToDarkness(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerCriticalHit(Enemy* enemy, CharacterID characterId) override;
    void onAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    ReturnToDarknessTables mTable;bool wasActivated;
};