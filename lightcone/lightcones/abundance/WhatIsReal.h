#pragma once

#include "..\..\LightCone.h"

class WhatIsReal : public LightCone {
public:
    WhatIsReal(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getBreakEffect() const;
    float getHealRate() const;
    float getHealValue() const;
};