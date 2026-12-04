#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/nihility/loopTables/LoopTables.h"
//@class : Loop :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class Loop : public Lightcone {
public:
    Loop(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId)//@class : Loop :
//
//@class : detail
// @@
//
//@class public

 override;
    void onInspectEnemy(BattleContext& ctx, Enemy* target, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* target, CharacterID characterId) override;
private:
    
    LoopTables mTable;bool inspectBoosted;
    BuffEntry buff;
};
