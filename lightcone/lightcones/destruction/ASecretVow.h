#pragma once

#include "../../LightCone.h"

class ASecretVow : public LightCone {
public:
    ASecretVow(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
private:
    float getDmgBoost() const;
    bool isTargetHpHigher(BattleContext& ctx, Enemy* enemy) const;
    BuffEntry dmgAllBuff;
    bool conditionalDmgApplied;
};