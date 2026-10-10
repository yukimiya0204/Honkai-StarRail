#pragma once

#include "..\..\LightCone.h"

class ReturnToDarkness : public LightCone {
public:
    ReturnToDarkness(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getCritRateBoost() const;
    float getBaseRate() const;
    bool wasActivated;
};