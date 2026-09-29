#pragma once

#include "../../LightCone.h"

class JourneyForeverPeaceful : public LightCone {
public:
    JourneyForeverPeaceful(int rank);
    void onEquip(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    float getShieldBoost() const;
    float getDmgBoost() const;
    bool isActivated = false;
};