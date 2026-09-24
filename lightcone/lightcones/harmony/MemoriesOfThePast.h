#pragma once

#include "../../LightCone.h"

class MemoriesOfThePast : public LightCone {
public:
    MemoriesOfThePast(int rank);
    void onEquip(Character* character) override;
    void onAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onMyTurnStart(Character* character, BattleContext& ctx) override;
private:
    float getBreakEffect() const;
    float getEP() const;
    bool available = true;
};