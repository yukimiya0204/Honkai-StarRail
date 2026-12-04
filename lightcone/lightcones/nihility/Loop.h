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
    void onEquip(CharacterID characterId)override;
    void onInspectEnemy(Enemy* target, CharacterID characterId) override;
    void onInspectEnemyEnd(Enemy* target, CharacterID characterId) override;
private:
    
    LoopTables mTable;bool inspectBoosted;
    BuffEntry buff;
};
