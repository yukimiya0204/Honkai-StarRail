#pragma once

#include "../../LightCone.h"

class JourneyForeverPeaceful : public LightCone {
public:
    JourneyForeverPeaceful(int rank);
    void onEquip(Character* character) override;
    void onTurnStart(Character* character, BattleContext& ctx) override;
private:
    float getShieldBoost() const;
    float getDmgBoost() const;
    bool isActivated = false;
};