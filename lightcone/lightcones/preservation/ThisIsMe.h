#pragma once

#include "..\..\LightCone.h"

class ThisIsMe : public LightCone {
public:
    ThisIsMe(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select) override;
    float getAdditiveValue(BattleContext& ctx, Unit_ID enemy_id);

private:
    float getDefBoost() const;
    float getMagnification() const;
    std::vector<Unit_ID> activatedEnemies;
};