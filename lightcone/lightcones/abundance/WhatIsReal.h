#pragma once

#include "../../LightCone.h"

class WhatIsReal : public LightCone {
public:
    WhatIsReal(int rank);
    void onEquip(Character* character) override;
    void onBasicAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getBreakEffect() const;
    float getHealRate() const;
    float getHealValue() const;
};