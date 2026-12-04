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
    void onEquip(Battle//@class : ConcertForTwo :
//
//@class : detail
// @@
//
//@class public

Context& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    ConcertForTwoTables mTable;
};