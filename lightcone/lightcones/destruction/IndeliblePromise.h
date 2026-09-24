#pragma once

#include "../../LightCone.h"

class IndeliblePromise : public LightCone {
public:
    IndeliblePromise(int rank);
    void onEquip(Character* character) override;
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getBreakEffect() const;
    float getCritRateBoost() const;
};