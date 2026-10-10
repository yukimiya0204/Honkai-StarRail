#pragma once

#include "..\..\LightCone.h"

class SharedFeeling : public LightCone {
public:
    SharedFeeling(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getHealingBoost() const;
    float getEP() const;
};