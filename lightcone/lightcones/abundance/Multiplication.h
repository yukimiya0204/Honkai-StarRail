#pragma once

#include "..\..\LightCone.h"

class Multiplication : public LightCone {
public:
    Multiplication(int rank);
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getActionPoints() const;
};
