#pragma once

#include "../../LightCone.h"

class HiddenShadow : public LightCone {
public:
    HiddenShadow(int rank);
    void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onBasicAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;

private:
    float getBasicAttackBoost() const;
    bool nextBasicBoosted;
};
