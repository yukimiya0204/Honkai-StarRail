#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/aDreamScentedInWheatTables/ADreamScentedInWheatTables.h"
//@class : ADreamScentedInWheat :
//
//@class : detail
// @@
//
//@class public

class ADreamScentedInWheat : public Lightcone {
public:
    ADreamScentedInWheat(int rank);
    void onEquip(CharacterID characterId) override;
private:

    ADreamScentedInWheatTables mTable;
};