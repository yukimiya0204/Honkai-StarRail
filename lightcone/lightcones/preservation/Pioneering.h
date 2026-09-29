#pragma once

#include "../../LightCone.h"

class Pioneering : public LightCone {
public:
    Pioneering(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerBreakEff(BattleContext& ctx, Enemy* enemy) override;
private:
    float getHpHealRate() const;
};
