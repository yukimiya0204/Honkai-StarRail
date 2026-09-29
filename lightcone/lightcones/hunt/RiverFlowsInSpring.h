#pragma once

#include "../../LightCone.h"

class RiverFlowsInSpring : public LightCone {
public:
    RiverFlowsInSpring(int rank);
    void onBattleStart(BattleContext& ctx) override;
    void onHit(BattleContext& ctx, Enemy* enemy) override;
    void onMyTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getSpdBoost() const;
    float getDmgBoost() const;
    bool suspended = false;
    void applyBuffs(BattleContext& ctx, bool isTurnEnd);
};