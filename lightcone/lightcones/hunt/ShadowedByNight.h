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
    void onEquip(CharacterID characterId) override;
    void onBattleStart(CharacterID characterId) override;
    void onMyTurnStart(CharacterID characterId) override;
    void onWarmerBreakEff(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    ShadowedByNightTables mTable;void grantSpdBoost();
    bool isActivated = false;
};