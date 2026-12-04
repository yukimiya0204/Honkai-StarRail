#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/nowhereToRunTables/NowhereToRunTables.h"
//@class : NowhereToRun :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class NowhereToRun : public Lightcone {
public:
    NowhereToRun(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerKill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    NowhereToRunTables mTable;
};