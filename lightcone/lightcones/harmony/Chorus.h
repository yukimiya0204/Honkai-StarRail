#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/chorusTables/ChorusTables.h"
//@class : Chorus :
//
//@class : detail
// @@
//
//@class public
// @func : onBattleStart

class Chorus : public Lightcone {
public:
    Chorus(int rank);

    void onBattleStart(BattleContext& ctx, Charact//@class : Chorus :
//
//@class : detail
// @@
//
//@class public

erID characterId) override;

private:

    ChorusTables mTable;
};
