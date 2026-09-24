#pragma once

#include "../../LightCone.h"

class TrendOfTheUniversalMarket : public LightCone {
public:
    TrendOfTheUniversalMarket(int rank);
    void onEquip(Character* character) override;
    void onHit(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getDefBoost() const;
    float getBurnDamage() const;
    float getBaseRate() const;
};