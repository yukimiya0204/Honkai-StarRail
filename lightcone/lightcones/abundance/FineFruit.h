#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/fineFruitTables/FineFruitTables.h"
//@class : FineFruit :
//
//@class : detail
// @@
//
//@class public
// @func : onBattleStart

class FineFruit : public Lightcone {
public:
    FineFruit(int rank);
    void onBattleStart(BattleContext& //@class : FineFruit :
//
//@class : detail
// @@
//
//@class public

ctx, CharacterID characterId) override;
private:

    FineFruitTables mTable;
};
