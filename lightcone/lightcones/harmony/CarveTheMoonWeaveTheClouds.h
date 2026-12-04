#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/harmony/carveTheMoonWeaveTheCloudsTables/CarveTheMoonWeaveTheCloudsTables.h"
//@class : CarveTheMoonWeaveTheClouds :
//
//@class : detail
// @@
//
//@class public
// @func : eaveTheClouds

class CarveTheMoonWeaveTheClouds : public Lightcone {
public:
    CarveTheMoonW//@class : CarveTheMoonWeaveTheClouds :
//
//@class : detail
// @@
//
//@class public

eaveTheClouds(int rank);
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerDeath(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    CarveTheMoonWeaveTheCloudsTables mTable;enum Effect {
        EFFECT_ATK_UP,
        EFFECT_CRIT_DMG_UP,
        EFFECT_ENERGY_REGEN_UP
    };

};