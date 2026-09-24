#pragma once

#include "../../LightCone.h"

class PastAndFuture : public LightCone {
public:
    PastAndFuture(int rank);
    void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getDmgBoost() const;
    Character* getNextAlly(Character* character, BattleContext& ctx) const;
};