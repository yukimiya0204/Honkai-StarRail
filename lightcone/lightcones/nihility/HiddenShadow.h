#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/nihility/hiddenShadowTables/HiddenShadowTables.h"
#include "../../../battle/damage/damageCalcs/lightconesCalc/HiddenShadow/HiddenShadowCalc.h"

class HiddenShadow : public lightcone {
public:
    HiddenShadow(int rank);
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:
    HiddenShadowDamageCalc mDamageCalc;
    HiddenShadowTables mTable;
    bool nextBasicBoosted;
};
