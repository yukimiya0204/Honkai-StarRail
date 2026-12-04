#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/hunt/swordplayTables/SwordplayTables.h"
//@class : Swordplay :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class Swordplay : public Lightcone {
public:
    Swordplay(int rank);
    void onEquip(BattleContext& ctx, CharacterI//@class : Swordplay :
//
//@class : detail
// @@
//
//@class public

D characterId) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
private:
    
    SwordplayTables mTable;std::vector<Enemy*> affectedEnemies;
    bool isActivated = false;
};