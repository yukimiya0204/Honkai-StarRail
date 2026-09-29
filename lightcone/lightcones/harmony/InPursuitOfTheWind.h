#pragma once

#include "../../LightCone.h"

class InPursuitOfTheWind : public LightCone {
public:
    InPursuitOfTheWind(int rank);
    void onBattleStart(BattleContext& ctx) override;
private:
    float getBreakEffectBoost() const;
};