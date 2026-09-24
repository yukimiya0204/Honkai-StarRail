#pragma once

#include "../../LightCone.h"

class FinalVictor : public LightCone {
public:
    FinalVictor(int rank);
    void onEquip(Character* character) override;
    void onWarmerCriticalHit(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onTurnEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    int maxStackCount = 4;
    bool isCritOnAttack = false;
};