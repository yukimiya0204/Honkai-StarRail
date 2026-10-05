#pragma once

#include "..\..\LightCone.h"

class WeAreWildfire : public LightCone {
public:
    WeAreWildfire(int rank);
    void onBattleStart(BattleContext& ctx) override;
private:
    float getHealRate() const;
    float getMigrationRate() const;
};