#pragma once

#include "../../LightCone.h"

class Chorus : public LightCone {
public:
    Chorus(int rank);

    // 戦闘開始時にATKをブースト
    void onEquip(Character* character)    override;

private:
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値

    float AttackBoost;
};
