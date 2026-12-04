#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/nihility/hiddenShadowTables/HiddenShadowTables.h"
#include "../../../battle/calcs/damageCalcs/lightconesCalc/HiddenShadow/HiddenShadowCalc.h"

class HiddenShado//@class : HiddenShadow :
//
//@class : detail
// @@
//
//@class public

w : public Lightcone {
public:
    HiddenShadow(int rank);
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:
    HiddenShadowDamageCalc mDamageCalc;
    HiddenShadowTables mTable;
    bool nextBasicBoosted;
};
