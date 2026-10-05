#pragma once

#include "..\..\LightCone.h"

class WoofWalkTime : public LightCone {
public:
    WoofWalkTime(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
    void onDoT(BattleContext& ctx, Enemy* enemy) override;
    void onDoTEnd(BattleContext& ctx, Enemy* enemy) override;
private:
    float getAtkBoost() const;
    float getDmgBoost() const;
    BuffEntry dmgAllBuff;
    bool isDmgBuffActive;
};