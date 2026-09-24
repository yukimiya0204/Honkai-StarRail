#pragma once

#include "../../LightCone.h"

class SharedFeeling : public LightCone {
public:
    SharedFeeling(int rank);
    void onEquip(Character* character) override;
    void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getHealingBoost() const;
    float getEP() const;
};