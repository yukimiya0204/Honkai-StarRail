#pragma once

#include "../../LightCone.h"

class UnderTheBlueSky : public LightCone {
public:
    UnderTheBlueSky(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerKill(BattleContext& ctx) override;
private:
    float getAtkBoost() const;
    float getCritRateBoost() const;
};