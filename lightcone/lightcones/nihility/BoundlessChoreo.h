#pragma once

#include "..\..\LightCone.h"

class BoundlessChoreo : public LightCone {
public:
    BoundlessChoreo(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
private:
    float getCritRateBoost() const;
    float getCritDmgBoost() const;
    bool isActivated = false;
};