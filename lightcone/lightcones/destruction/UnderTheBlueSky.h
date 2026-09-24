#pragma once

#include "../../LightCone.h"

class UnderTheBlueSky : public LightCone {
public:
    UnderTheBlueSky(int rank);
    void onEquip(Character* character) override;
    void onWarmerKill(Character* character, BattleContext& ctx) override;
private:
    float getAtkBoost() const;
    float getCritRateBoost() const;
};