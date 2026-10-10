#pragma once

#include "..\..\LightCone.h"

class AfterTheCharmonyFall : public LightCone {
public:
    AfterTheCharmonyFall(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getBreakEffect() const;
    float getSpdBoost() const;
};