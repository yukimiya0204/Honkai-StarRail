#pragma once

#include "..\..\LightCone.h"

class GeniusesRepose : public LightCone {
public:
    GeniusesRepose(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerKill(BattleContext& ctx) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
};