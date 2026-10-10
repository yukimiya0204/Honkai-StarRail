#pragma once

#include "..\..\LightCone.h"

class Defense : public LightCone {
public:
    Defense(int rank);
    void onEquip(BattleContext& ctx) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getHpHealRate() const;
};
