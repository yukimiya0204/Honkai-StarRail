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
    void onBattleStart(CharacterID characterId) override;
private:

    FineFruitTables mTable;
};
