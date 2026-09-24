#pragma once

#include "../../LightCone.h"

class BoundlessChoreo : public LightCone {
public:
    BoundlessChoreo(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getCritRateBoost() const;
    float getCritDmgBoost() const;
    bool isActivated = false;
};