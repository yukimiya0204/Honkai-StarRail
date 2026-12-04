#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/sneeringTables/SneeringTables.h"
//@class : Sneering :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class Sneering : public Lightcone {
public:
    Sneering(int rank);
    void onEquip(CharacterID characterId) override;
private:
    SneeringTables mTable;
};
