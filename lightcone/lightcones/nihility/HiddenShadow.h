#pragma once

#include "..\..\LightCone.h"
#include "../../../common/tables/lightConeStatusTables/nihility/hiddenShadowTables/HiddenShadowTables.h"
#include "../../../battle/damage/damageCalcs/lightConesCalc/HiddenShadow/HiddenShadowCalc.h"

class HiddenShadow : public LightCone {
public:
    HiddenShadow(int rank);
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:
    HiddenShadowDamageCalc mDamageCalc;
    HiddenShadowTables mTable;
    bool nextBasicBoosted;
};
