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
    void onEquip(BattleC//@class : PoisedToBloom :
//
//@class : detail
// @@
//
//@class public

ontext& ctx, CharacterID characterId) override;    
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    PoisedToBloomTables mTable;
};