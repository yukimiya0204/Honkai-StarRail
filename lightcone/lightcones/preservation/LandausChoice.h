#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/landausChoiceTables/LandausChoiceTables.h"
//@class : LandausChoice :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class LandausChoice : public Lightcone {
public:
    LandausChoice(int rank);
    void onEquip(Ba//@class : LandausChoice :
//
//@class : detail
// @@
//
//@class public

ttleContext& ctx, CharacterID characterId) override;
private:

    LandausChoiceTables mTable;
};