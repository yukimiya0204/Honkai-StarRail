#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/seeYouAtTheEndTables/SeeYouAtTheEndTables.h"
//@class : SeeYouAtTheEnd :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class SeeYouAtTheEnd : public Lightcone {
public:
    SeeYouAtTheEnd(int rank);
    void onEquip(Battle//@class : SeeYouAtTheEnd :
//
//@class : detail
// @@
//
//@class public

Context& ctx, CharacterID characterId) override;
private:

    SeeYouAtTheEndTables mTable;
};