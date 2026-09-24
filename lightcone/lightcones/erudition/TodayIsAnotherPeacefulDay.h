#pragma once

#include "../../LightCone.h"

class TodayIsAnotherPeacefulDay : public LightCone {
public:
    TodayIsAnotherPeacefulDay(int rank);
    void onBattleStart(Character* character, BattleContext& ctx) override;
private:
    float getDamagePerEnergy() const;
    int maxStack = 160;
};