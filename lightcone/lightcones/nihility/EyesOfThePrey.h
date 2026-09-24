#pragma once

#include "../../LightCone.h"

class EyesOfThePrey : public LightCone {
public:
    EyesOfThePrey(int rank);
    void onEquip(Character* character) override;
private:
    float getEffectHitBoost() const;
    float getDotDmgBoost() const;
};