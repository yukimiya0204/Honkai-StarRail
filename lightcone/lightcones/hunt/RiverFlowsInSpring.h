#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/hunt/riverFlowsInSpringTables/RiverFlowsInSpringTables.h"

class RiverFlowsInSpring : public Lightcone {
public:
    RiverFlowsInSpring(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onMyTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, CharacterID characterId) override;
private:
    
    RiverFlowsInSpringTables mTable;bool suspended = false;
    void applyBuffs(BattleContext& ctx, bool isTurnEnd);
};