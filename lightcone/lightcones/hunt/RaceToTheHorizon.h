#pragma once

#include "../../LightCone.h"

class RaceToTheHorizon : public LightCone {
public:
    RaceToTheHorizon(int rank);
    void onEquip(Character* character) override;
    void onFollowUpAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    int threshold = 10;
};