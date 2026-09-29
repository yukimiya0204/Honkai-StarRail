#pragma once

#include "../../LightCone.h"

class UntoTomorrowsMorrow : public LightCone {
public:
    UntoTomorrowsMorrow(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    void applyDmgBoost(BattleContext& ctx);
    float getHealingBoost() const;
    float getDmgBoost() const;
};