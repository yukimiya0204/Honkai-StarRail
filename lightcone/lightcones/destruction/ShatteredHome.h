#pragma once

#include "../../LightCone.h"

class ShatteredHome : public LightCone {
public:
    ShatteredHome(int rank);
    void onEquip(Character* character) override;
    void onAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getDmgBoost() const;
    BuffEntry buff;
};
