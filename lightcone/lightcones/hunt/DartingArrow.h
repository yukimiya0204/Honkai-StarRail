#pragma once

#include "..\..\LightCone.h"

class DartingArrow : public LightCone {
public:
    DartingArrow(int rank);

    // 敵を撃破したときにATKをブースト
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;

private:
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値
};
