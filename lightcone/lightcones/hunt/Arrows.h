#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/arrowsTables/ArrowsTables.h"
//@class : Arrows :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class Arrows : public Lightcone {
public:
    Arrows(int rank);

    // 戦闘開始時にCRIT率をブースト
    void onEquip(CharacterID characterId)    override;

private:


    ArrowsTables mTable;
};
