#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/preservation/thisIsMeTables/ThisIsMeTables.h"
//@class : ThisIsMe :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : getAdditiveValue

class ThisIsMe : public Lightcone {
public:
    ThisIsMe(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerUltimateEnd(std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
    float getAdditiveValue(Unit_ID enemy_id);

private:
    
    ThisIsMeTables mTable;std::vector<Unit_ID> activatedEnemies;
};