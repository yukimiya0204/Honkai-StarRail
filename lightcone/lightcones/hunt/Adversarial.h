#pragma once

#include "..\..\LightCone.h"

class Adversarial : public LightCone {
public:
    Adversarial(int rank);

    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;

private:
    float getSpeedBoost() const;
};
