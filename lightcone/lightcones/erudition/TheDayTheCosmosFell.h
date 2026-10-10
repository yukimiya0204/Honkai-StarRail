#pragma once

#include "..\..\LightCone.h"

class TheDayTheCosmosFell : public LightCone {
public:
    TheDayTheCosmosFell(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    bool hasMatchingWeakness(BattleContext& ctx, Enemy* enemy) const;
};