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
    void onEquip(BattleC//@class : NowhereToRun :
//
//@class : detail
// @@
//
//@class public

ontext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    NowhereToRunTables mTable;
};