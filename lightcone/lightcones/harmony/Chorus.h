#pragma once

#include "../../LightCone.h"

class Chorus : public LightCone {
public:
    Chorus(int rank);

    void onBattleStart(Character* character, BattleContext& ctx) override;

private:
    float getAttackBoost() const;
};
