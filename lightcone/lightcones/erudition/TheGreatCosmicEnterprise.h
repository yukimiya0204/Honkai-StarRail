#pragma once

#include "../../LightCone.h"

class TheGreatCosmicEnterprise : public LightCone {
public:
    TheGreatCosmicEnterprise(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:    
    float getAtkBoost() const;
    float getAllDmgBoost() const;
    int maxStack;
    BuffEntry allDmgBuff;
};