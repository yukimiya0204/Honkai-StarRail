#pragma once

#include "../../LightCone.h"

class DartingArrow : public LightCone {
public:
    DartingArrow(int rank);

    // 敵を撃破したときにATKをブースト
    void onKill(Character* character, BattleContext& ctx) override;

private:
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値

    float AttackBoost;
};
