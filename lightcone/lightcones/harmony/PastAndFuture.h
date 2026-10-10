#pragma once

#include "..\..\LightCone.h"

class PastAndFuture : public LightCone {
public:
    PastAndFuture(int rank);
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getDmgBoost() const;
    Character* getNextAlly(BattleContext& ctx) const;
};