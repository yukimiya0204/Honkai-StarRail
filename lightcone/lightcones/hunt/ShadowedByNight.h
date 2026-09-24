#pragma once

#include "../../LightCone.h"

class ShadowedByNight : public LightCone {
public:
    ShadowedByNight(int rank);
    void onEquip(Character* character) override;
    void onBattleStart(Character* character, BattleContext& ctx) override;
    void onMyTurnStart(Character* character, BattleContext& ctx) override;
    void onWarmerBreakEff(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getBreakEffect() const;
    float getSpdBoost() const;
    void grantSpdBoost(Character* character);
    bool isActivated = false;
};