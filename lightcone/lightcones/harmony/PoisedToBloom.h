#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/poisedToBloomTables/PoisedToBloomTables.h"
//@class : PoisedToBloom :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class PoisedToBloom : public Lightcone {
public:
    PoisedToBloom(int rank);
    void onEquip(CharacterID characterId) override;    
    void onBattleStart(CharacterID characterId) override;
private:

    PoisedToBloomTables mTable;
};