#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/underTheBlueSkyTables/UnderTheBlueSkyTables.h"
//@class : UnderTheBlueSky :
//
//@class : detail
// @@
//
//@class public

class UnderTheBlueSky : public Lightcone {
public:
    UnderTheBlueSky(int rank);
    void onE//@class : UnderTheBlueSky :
//
//@class : detail
// @@
//
//@class public

quip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    UnderTheBlueSkyTables mTable;
};