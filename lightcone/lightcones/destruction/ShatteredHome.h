#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/shatteredHomeTables/ShatteredHomeTables.h"
//@class : ShatteredHome :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class ShatteredHome : public Lightcone {
public:
    ShatteredHome(int rank);
    void onEquip(Battl//@class : ShatteredHome :
//
//@class : detail
// @@
//
//@class public

eContext& ctx, CharacterID characterId) override;
    void onAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    ShatteredHomeTables mTable;BuffEntry buff;
};
