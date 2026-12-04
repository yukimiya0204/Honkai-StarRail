#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/harmony/memoriesOfThePastTables/MemoriesOfThePastTables.h"
//@class : MemoriesOfThePast :
//
//@class : detail
// @@
//
//@class public

class MemoriesOfThePast : public Lightcone {
public:
    MemoriesOfThePast(int rank);
    void o//@class : MemoriesOfThePast :
//
//@class : detail
// @@
//
//@class public

nEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    MemoriesOfThePastTables mTable;bool available = true;
};