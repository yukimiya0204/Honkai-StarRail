#pragma once

#include "..\..\LightCone.h"

class IndeliblePromise : public LightCone {
public:
    IndeliblePromise(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getBreakEffect() const;
    float getCritRateBoost() const;
};