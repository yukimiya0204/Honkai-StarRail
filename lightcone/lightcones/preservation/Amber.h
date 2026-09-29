#pragma once

#include "../../LightCone.h"

class Amber : public LightCone {
public:
    Amber(int rank);

    void onEquip(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;

private:
    float getDefBoost() const;
    void updateLowHpBoost(BattleContext& ctx);

    bool lowHpBoostActive;
};
