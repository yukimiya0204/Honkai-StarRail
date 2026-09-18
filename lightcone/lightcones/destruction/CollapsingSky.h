#pragma once

#include "../../LightCone.h"

class CollapsingSky : public LightCone {
public:
    CollapsingSky(int rank);

    // 通常攻撃・スキルの与ダメージをブースト
    void onEquip(Character* character)    override;

private:
    float getDmgBoost() const; //重層数に応じた与ダメブースト値

    float DmgBoost;
};
