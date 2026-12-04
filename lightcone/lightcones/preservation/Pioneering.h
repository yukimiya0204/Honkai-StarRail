#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/pioneeringTables/PioneeringTables.h"
//@class : Pioneering :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class Pioneering : public Lightcone {
public:
    Pioneering(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerBreakEff(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    PioneeringTables mTable;
};
