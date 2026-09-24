#pragma once

#include "../../LightCone.h"

class WeAreWildfire : public LightCone {
public:
    WeAreWildfire(int rank);
    void onBattleStart(Character* character, BattleContext& ctx) override;
private:
    float getHealRate() const;
    float getMigrationRate() const;
};