#pragma once

#include "../../LightCone.h"

class HeyOverHere : public LightCone {
public:
    HeyOverHere(int rank);
    void onEquip(Character* character) override;
    void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getHpRate() const;
    float getHealingBoost() const;
};