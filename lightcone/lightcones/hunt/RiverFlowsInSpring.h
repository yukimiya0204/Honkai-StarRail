#pragma once

#include "../../LightCone.h"

class RiverFlowsInSpring : public LightCone {
public:
    RiverFlowsInSpring(int rank);
    void onBattleStart(Character* character, BattleContext& ctx) override;
    void onHit(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onMyTurnEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getSpdBoost() const;
    float getDmgBoost() const;
    bool suspended = false;
    void applyBuffs(Character* character, bool isTurnEnd);
};