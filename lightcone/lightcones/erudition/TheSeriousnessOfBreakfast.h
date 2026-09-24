#pragma once

#include "../../LightCone.h"

class TheSeriousnessOfBreakfast : public LightCone {
public:
    TheSeriousnessOfBreakfast(int rank);
    void onEquip(Character* character) override;
    void onWarmerKill(Character* character, BattleContext& ctx) override;
private:
    float getDmgBoost() const;
    float getAtkBoost() const;
    int stackCount = 0;
};