#pragma once

#include "../../LightCone.h"

class Sagacity : public LightCone {
public:
    Sagacity(int rank);
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;

private:
    float getUltAtkBoost() const;
};
