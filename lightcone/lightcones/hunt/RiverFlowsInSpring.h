#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/hunt/riverFlowsInSpringTables/RiverFlowsInSpringTables.h"
//@class : RiverFlowsInSpring :
//
//@class : detail
// @@
//
//@class public
// @func : applyBuffs

class RiverFlowsInSpring : public Lightcone {
public:
    RiverFlowsInSpring(int rank);
    void onBattleStart(CharacterID characterId) override;
    void onHit(Enemy* enemy, CharacterID characterId) override;
    void onMyTurnEnd(std::vector<Enemy*>& targetEnemies, CharacterID characterId) override;
private:
    
    RiverFlowsInSpringTables mTable;
    bool isBuffActive;
    void applyBuffs();
};