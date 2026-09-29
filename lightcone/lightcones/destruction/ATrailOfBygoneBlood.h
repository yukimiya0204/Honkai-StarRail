#pragma once

#include "../../LightCone.h"

class ATrailOfBygoneBlood : public LightCone {
public:
    ATrailOfBygoneBlood(int rank);
    void onEquip(BattleContext& ctx) override;
private:
    float getCritRateBoost() const;
    float getSkillAndUltDmgBoost() const;
};