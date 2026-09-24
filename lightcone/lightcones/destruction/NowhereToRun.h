#pragma once

#include "../../LightCone.h"

class NowhereToRun : public LightCone {
public:
    NowhereToRun(int rank);
    void onEquip(Character* character) override;
    void onWarmerKill(Character* character, BattleContext& ctx) override;
private:
    float getAtkBoost() const;
    float getHealMultiplier() const;
};