#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/aTrailOfBygoneBloodTables/ATrailOfBygoneBloodTables.h"
//@class : ATrailOfBygoneBlood :
//
//@class : detail
// @@
//
//@class public

class ATrailOfBygoneBlood : public Lightcone {
public:
    ATrailOfBygoneBlood(int rank//@class : ATrailOfBygoneBlood :
//
//@class : detail
// @@
//
//@class public

);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    ATrailOfBygoneBloodTables mTable;
};