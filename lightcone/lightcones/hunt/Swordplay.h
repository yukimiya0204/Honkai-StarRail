#pragma once

#include "../../LightCone.h"

class Swordplay : public LightCone {
public:
    Swordplay(int rank);
    void onEquip(Character* character) override;
    void onAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies) override;
private:
    float getDmgBoost() const;
    std::vector<Enemy*> affectedEnemies;
    int maxStack = 5;
    bool isActivated = false;
};