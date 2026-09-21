#pragma once

#include "../../LightCone.h"

class Mediation : public LightCone {
public:
    Mediation(int rank);
    void onBattleStart(Character* character, BattleContext& ctx) override;
private:
    float getSpdBoost() const;
};
