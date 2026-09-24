#pragma once

#include "../../LightCone.h"

class ItsShowtime : public LightCone {
public:
    ItsShowtime(int rank);
    void onBattleStart(Character* character, BattleContext& ctx) override;
    void onTurnStart(Character* character, BattleContext& ctx) override;
    void onDebuffApplied(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getAtkBoost() const;
    float getDmgBoost() const;
    const int maxStack = 3;
    const float threshold = 0.80f;
};