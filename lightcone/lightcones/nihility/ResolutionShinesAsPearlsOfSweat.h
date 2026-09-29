#pragma once

#include "../../LightCone.h"

class ResolutionShinesAsPearlsOfSweat : public LightCone {
public:
    ResolutionShinesAsPearlsOfSweat(int rank);
    void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
private:
    float getDefDownBoost() const;
    float getBaseRate() const;
};