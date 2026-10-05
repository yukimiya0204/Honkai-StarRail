#pragma once

#include "..\..\LightCone.h"

class CarveTheMoonWeaveTheClouds : public LightCone {
public:
    CarveTheMoonWeaveTheClouds(int rank);
    void onMyTurnStart(BattleContext& ctx) override;
    void onWarmerDeath(BattleContext& ctx, Enemy* enemy) override;
private:
    enum Effect {
        EFFECT_ATK_UP,
        EFFECT_CRIT_DMG_UP,
        EFFECT_ENERGY_REGEN_UP
    };

    float getAtkBoost() const;
    float getCritDmgBoost() const;
    float getEnergyRegenBoost() const;
    int previousEffect = -1;
};