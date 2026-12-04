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
    void onEquip(//@class : ReturnToDarkness :
//
//@class : detail
// @@
//
//@class public

BattleContext& ctx, CharacterID characterId) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    ReturnToDarknessTables mTable;bool wasActivated;
};