#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/sagacityTables/SagacityTables.h"
//@class : Sagacity :
//
//@class : detail
// @@
//
//@class public
// @func : onWarmerUltimate

class Sagacity : public Lightcone {
public:
    Sagacity(int rank);
    void onWarmerUltimate(BattleContext& c//@class : Sagacity :
//
//@class : detail
// @@
//
//@class public

tx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    SagacityTables mTable;
};
