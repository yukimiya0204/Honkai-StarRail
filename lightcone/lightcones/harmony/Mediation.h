#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/mediationTables/MediationTables.h"
//@class : Mediation :
//
//@class : detail
// @@
//
//@class public
// @func : onBattleStart

class Mediation : public Lightcone {
public:
    Mediation(int rank);
    void onBattleStart(BattleContext& ct//@class : Mediation :
//
//@class : detail
// @@
//
//@class public

x, CharacterID characterId) override;
private:

    MediationTables mTable;
};
