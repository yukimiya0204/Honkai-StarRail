#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/parameters/lightlightconeeters/harmony/carveTheMoonWeaveTheCloudsTables/CarveTheMoonWeaveTheCloudsTables.h"
class CarveTheMoonWeaveTheClouds : public LightCone {
public:
    CarveTheMoonWeaveTheClouds(int rank);
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerDeath(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    CarveTheMoonWeaveTheCloudsTables mTable;enum Effect {
        EFFECT_ATK_UP,
        EFFECT_CRIT_DMG_UP,
        EFFECT_ENERGY_REGEN_UP
    };

};