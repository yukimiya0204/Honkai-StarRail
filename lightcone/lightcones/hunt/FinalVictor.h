#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/hunt/finalVictorTables/FinalVictorTables.h"
//@class : FinalVictor :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class FinalVictor : public Lightcone {
public:
    FinalVictor(int rank);
    void onEquip(BattleContext& ctx, //@class : FinalVictor :
//
//@class : detail
// @@
//
//@class public

CharacterID characterId) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, CharacterID characterId) override;
private:
    
    FinalVictorTables mTable;bool isCritOnAttack = false;
};