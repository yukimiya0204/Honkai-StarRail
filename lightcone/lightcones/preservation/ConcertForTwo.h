#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/preservation/concertForTwoTables/ConcertForTwoTables.h"
//@class : ConcertForTwo :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class ConcertForTwo : public Lightcone {
public:
    ConcertForTwo(int rank);
    void onEquip(CharacterID characterId) override;
    void onTurnStart(CharacterID characterId) override;
private:
    ConcertForTwoTables mTable;
};