#pragma once

#include "..\..\LightCone.h"

class HeyOverHere : public LightCone {
public:
    HeyOverHere(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getHpRate() const;
    float getHealingBoost() const;
};