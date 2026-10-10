#pragma once

#include "..\..\LightCone.h"

class ShatteredHome : public LightCone {
public:
    ShatteredHome(int rank);
    void onEquip(BattleContext& ctx) override;
    void onAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getDmgBoost() const;
    BuffEntry buff;
};
