#pragma once

#include "../../LightCone.h"

class Cornucopia : public LightCone {
public:
    Cornucopia(int rank);

    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;

private:
    float getHealingBoost() const; //重層数に応じた治療量ブースト値

};
