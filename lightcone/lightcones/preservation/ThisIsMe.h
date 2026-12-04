#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/preservation/thisIsMeTables/ThisIsMeTables.h"
//@class : ThisIsMe :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : getAdditiveValue

class ThisIsMe : public Lightcone {
public:
    ThisIsMe(int rank);
    void onEquip(BattleContext& ctx, Char//@class : ThisIsMe :
//
//@class : detail
// @@
//
//@class public

acterID characterId) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
    float getAdditiveValue(BattleContext& ctx, Unit_ID enemy_id);

private:
    
    ThisIsMeTables mTable;std::vector<Unit_ID> activatedEnemies;
};