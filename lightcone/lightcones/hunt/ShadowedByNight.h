#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/hunt/shadowedByNightTables/ShadowedByNightTables.h"
//@class : ShadowedByNight :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : grantSpdBoost

class ShadowedByNight : public Lightcone {
public:
    ShadowedByNight(int rank);
    void onEquip(Batt//@class : ShadowedByNight :
//
//@class : detail
// @@
//
//@class public

leContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    ShadowedByNightTables mTable;void grantSpdBoost(BattleContext& ctx);
    bool isActivated = false;
};