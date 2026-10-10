#pragma once

#include "..\..\LightCone.h"

class TheSeriousnessOfBreakfast : public LightCone {
public:
    TheSeriousnessOfBreakfast(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getDmgBoost() const;
    float getAtkBoost() const;
    int stackCount = 0;
};