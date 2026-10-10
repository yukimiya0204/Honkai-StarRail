#pragma once

#include "..\..\LightCone.h"

class Sagacity : public LightCone {
public:
    Sagacity(int rank);
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;

private:
    float getUltAtkBoost() const;
};
