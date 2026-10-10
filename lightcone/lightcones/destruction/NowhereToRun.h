#pragma once

#include "..\..\LightCone.h"

class NowhereToRun : public LightCone {
public:
    NowhereToRun(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getAtkBoost() const;
    float getHealMultiplier() const;
};