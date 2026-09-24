#pragma once

#include "../../LightCone.h"

class PerfectTiming : public LightCone {
public:
    PerfectTiming(int rank);
    void onEquip(Character* character) override;
private:
    float getEffectRes() const;
    float getHealingBoost() const;
    float getLimit() const;

    float calcHealingBoost(Character* character) const;
};