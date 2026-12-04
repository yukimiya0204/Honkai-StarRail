#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/nihility/voidTables/VoidTables.h"
//@class : Void :
//
//@class : detail
// @@
//
//@class public
// @func : onBattleStart

class Void : public Lightcone {
public:
    Void(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID char//@class : Void :
//
//@class : detail
// @@
//
//@class public

acterId) override;

private:

    VoidTables mTable;
};
