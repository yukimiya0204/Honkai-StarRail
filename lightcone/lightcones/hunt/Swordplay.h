#pragma once

#include "..\..\LightCone.h"

class Swordplay : public LightCone {
public:
    Swordplay(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select) override;
private:
    float getDmgBoost() const;
    std::vector<Enemy*> affectedEnemies;
    int maxStack = 5;
    bool isActivated = false;
};