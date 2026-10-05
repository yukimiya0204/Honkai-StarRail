#pragma once

#include "..\..\LightCone.h"

class OnlySilenceRemains : public LightCone {
public:
    OnlySilenceRemains(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    void applyCritRateBuff(BattleContext& ctx);
    void checkCritRateBuff(BattleContext& ctx);
    float getAtkBoost() const;
    float getCritRateBoost() const;
    bool isActivated = false;
};