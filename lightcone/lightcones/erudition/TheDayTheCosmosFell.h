#pragma once

#include "../../LightCone.h"

class TheDayTheCosmosFell : public LightCone {
public:
    TheDayTheCosmosFell(int rank);
    void onEquip(Character* character) override;
    void onAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    bool hasMatchingWeakness(Character* character, Enemy* enemy) const;
};