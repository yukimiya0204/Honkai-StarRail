#pragma once

#include "../../LightCone.h"

class ReturnToDarkness : public LightCone {
public:
    ReturnToDarkness(int rank);
    void onEquip(Character* character) override;
    void onWarmerCriticalHit(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getCritRateBoost() const;
    float getBaseRate() const;
    bool wasActivated;
};