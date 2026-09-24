#pragma once

#include "../../LightCone.h"

class AfterTheCharmonyFall : public LightCone {
public:
    AfterTheCharmonyFall(int rank);
    void onEquip(Character* character) override;
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getBreakEffect() const;
    float getSpdBoost() const;
};