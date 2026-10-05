#pragma once

#include "..\..\LightCone.h"

class Loop : public LightCone {
public:
    Loop(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* target) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* target) override;
private:
    bool InspectBoosted;
    float getDamageBoost() const;
    BuffEntry buff;
};
