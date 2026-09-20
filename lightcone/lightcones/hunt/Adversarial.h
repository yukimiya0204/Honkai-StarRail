#pragma once

#include "../../LightCone.h"

class Adversarial : public LightCone {
public:
    Adversarial(int rank);

    void onWarmerKill(Character* character, BattleContext& ctx) override;

private:
    float getSpeedBoost() const;
};
