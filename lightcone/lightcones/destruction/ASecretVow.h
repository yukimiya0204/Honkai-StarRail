#pragma once

#include "../../LightCone.h"

class ASecretVow : public LightCone {
public:
    ASecretVow(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getDmgBoost() const;
    bool isTargetHpHigher(Character* character, Enemy* enemy) const;
    BuffEntry dmgAllBuff;
    bool conditionalDmgApplied;
};