#pragma once

#include "../../LightCone.h"

class OnlySilenceRemains : public LightCone {
public:
    OnlySilenceRemains(int rank);
    void onEquip(Character* character) override;
    void onBattleStart(Character* character, BattleContext& ctx) override;
    void onTurnStart(Character* character, BattleContext& ctx) override;
private:
    void applyCritRateBuff(Character* character, BattleContext& ctx);
    void checkCritRateBuff(Character* character, BattleContext& ctx);
    float getAtkBoost() const;
    float getCritRateBoost() const;
    bool isActivated = false;
};