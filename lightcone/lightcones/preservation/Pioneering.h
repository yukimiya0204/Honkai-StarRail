#pragma once

#include "../../LightCone.h"

class Pioneering : public LightCone {
public:
    Pioneering(int rank);
    void onEquip(Character* character) override;
    void onWarmerBreakEff(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getHpHealRate() const;
};
