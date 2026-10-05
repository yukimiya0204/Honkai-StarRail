#pragma once

#include "..\..\LightCone.h"

class FinalVictor : public LightCone {
public:
    FinalVictor(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy) override;
    void onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    int maxStackCount = 4;
    bool isCritOnAttack = false;
};