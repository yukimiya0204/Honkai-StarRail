#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/riverFlowsInSpringTables/RiverFlowsInSpringTables.h"
class RiverFlowsInSpring : public LightCone {
public:
    RiverFlowsInSpring(int rank);
    void onBattleStart(BattleContext& ctx) override;
    void onHit(BattleContext& ctx, Enemy* enemy) override;
    void onMyTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    
    RiverFlowsInSpringTables mTable;bool suspended = false;
    void applyBuffs(BattleContext& ctx, bool isTurnEnd);
};