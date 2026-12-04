#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/indeliblePromiseTables/IndeliblePromiseTables.h"
//@class : IndeliblePromise :
//
//@class : detail
// @@
//
//@class public

class IndeliblePromise : public Lightcone {
public:
    IndeliblePromise(int rank);
    void//@class : IndeliblePromise :
//
//@class : detail
// @@
//
//@class public

 onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    IndeliblePromiseTables mTable;
};