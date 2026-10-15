#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/harmony/carveTheMoonWeaveTheCloudsTables/CarveTheMoonWeaveTheCloudsTables.h"
class CarveTheMoonWeaveTheClouds : public LightCone {
public:
    CarveTheMoonWeaveTheClouds(int rank);
    void onMyTurnStart(BattleContext& ctx) override;
    void onWarmerDeath(BattleContext& ctx, Enemy* enemy) override;
private:
    
    CarveTheMoonWeaveTheCloudsTables mTable;enum Effect {
        EFFECT_ATK_UP,
        EFFECT_CRIT_DMG_UP,
        EFFECT_ENERGY_REGEN_UP
    };

};