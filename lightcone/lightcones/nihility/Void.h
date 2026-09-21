#pragma once

#include "../../LightCone.h"

class Void : public LightCone {
public:
    Void(int rank);
    void onBattleStart(Character* character, BattleContext& ctx) override;

private:
    float getEffectHitRate() const;
};
