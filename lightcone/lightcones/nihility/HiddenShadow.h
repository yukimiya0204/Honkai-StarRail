#pragma once

#include "..\..\LightCone.h"

class HiddenShadow : public LightCone {
public:
    HiddenShadow(int rank);
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;

private:
    float getBasicAttackBoost() const;
    bool nextBasicBoosted;
};
