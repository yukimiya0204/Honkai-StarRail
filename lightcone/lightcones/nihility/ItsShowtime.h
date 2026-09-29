#pragma once

#include "../../LightCone.h"

class ItsShowtime : public LightCone {
public:
    ItsShowtime(int rank);
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
    void onDebuffApplied(BattleContext& ctx, Enemy* enemy) override;
private:
    float getAtkBoost() const;
    float getDmgBoost() const;
    const int maxStack = 3;
    const float threshold = 0.80f;
};