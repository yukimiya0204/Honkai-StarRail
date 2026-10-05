#pragma once

#include "..\..\LightCone.h"

class ShadowedByNight : public LightCone {
public:
    ShadowedByNight(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
    void onWarmerBreakEff(BattleContext& ctx, Enemy* enemy) override;
private:
    float getBreakEffect() const;
    float getSpdBoost() const;
    void grantSpdBoost(BattleContext& ctx);
    bool isActivated = false;
};