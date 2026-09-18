#pragma once

#include "../../LightCone.h"

class Arrows : public LightCone {
public:
    Arrows(int rank);

    // 戦闘開始時にCRIT率をブースト
    void onEquip(Character* character)    override;

private:
    float getCritRateBoost() const; //重層数に応じたCRIT率ブースト値

    float CritRateBoost;
};
