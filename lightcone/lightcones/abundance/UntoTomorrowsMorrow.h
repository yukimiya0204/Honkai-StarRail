#pragma once

#include "../../LightCone.h"

class UntoTomorrowsMorrow : public LightCone {
public:
    UntoTomorrowsMorrow(int rank);
    void onEquip(Character* character) override;
    void onBattleStart(Character* character, BattleContext& ctx) override;
    void onTurnStart(Character* character, BattleContext& ctx) override;
private:
    void applyDmgBoost(Character* character);
    float getHealingBoost() const;
    float getDmgBoost() const;
};