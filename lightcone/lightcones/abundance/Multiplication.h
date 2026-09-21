#pragma once

#include "../../LightCone.h"

class Multiplication : public LightCone {
public:
    Multiplication(int rank);
    void onBasicAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getActionPoints() const;
};
