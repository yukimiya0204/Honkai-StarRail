#pragma once

#include "..\..\LightCone.h"

class ForTomorrowsJourney : public LightCone {
public:
    ForTomorrowsJourney(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getAtkBoost() const;
    float getDmgBoost() const;
};