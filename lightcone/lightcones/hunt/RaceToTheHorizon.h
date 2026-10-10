#pragma once

#include "..\..\LightCone.h"

class RaceToTheHorizon : public LightCone {
public:
    RaceToTheHorizon(int rank);
    void onEquip(BattleContext& ctx) override;
    void onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    int threshold = 10;
};