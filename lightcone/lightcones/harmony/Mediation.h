#pragma once

#include "../../LightCone.h"

class Mediation : public LightCone {
public:
    Mediation(int rank);
    void onBattleStart(BattleContext& ctx) override;
private:
    float getSpdBoost() const;
};
