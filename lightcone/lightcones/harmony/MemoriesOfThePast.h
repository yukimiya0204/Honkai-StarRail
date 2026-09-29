#pragma once

#include "../../LightCone.h"

class MemoriesOfThePast : public LightCone {
public:
    MemoriesOfThePast(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    float getBreakEffect() const;
    float getEP() const;
    bool available = true;
};