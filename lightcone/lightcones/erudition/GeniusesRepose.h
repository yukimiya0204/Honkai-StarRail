#pragma once

#include "../../LightCone.h"

class GeniusesRepose : public LightCone {
public:
    GeniusesRepose(int rank);
    void onEquip(Character* character) override;
    void onWarmerKill(Character* character, BattleContext& ctx) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
};