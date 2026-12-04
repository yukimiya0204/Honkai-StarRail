#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/mutualDemiseTables/MutualDemiseTables.h"
//@class : MutualDemise :
//
//@class : detail
// @@
//
//@class public

class MutualDemise : public Lightcone {
public:
    MutualDemise(int rank);
    
    void onTurnStart//@class : MutualDemise :
//
//@class : detail
// @@
//
//@class public

(BattleContext& ctx, CharacterID characterId) override;

private:
    
    MutualDemiseTables mTable;bool critRateActive;
};
