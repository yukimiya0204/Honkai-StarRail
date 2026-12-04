#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/erudition/theDayTheCosmosFellTables/TheDayTheCosmosFellTables.h"
//@class : TheDayTheCosmosFell :
//
//@class : detail
// @@
//
//@class public
// @func : hasMatchingWeakness

class TheDayTheCosmosFell : public Lightcone {
public:
    TheDayTheCosmosFell(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    TheDayTheCosmosFellTables mTable;bool hasMatchingWeakness(Enemy* enemy) const;
};