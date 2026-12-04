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
    void onEquip(CharacterID characterId) override;
    void onWarmerAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onMyTurnStart(CharacterID characterId) override;
private:
    
    MemoriesOfThePastTables mTable;bool available = true;
};