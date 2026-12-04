#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/preservation/amberTables/AmberTables.h"
//@class : Amber :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : updateLowHpBoost

class Amber : public Lightcone {
public:
    Amber(int rank);

    void onEquip(CharacterID characterId) override;
    void onTurnStart(CharacterID characterId) override;

private:
    
    AmberTables mTable;void updateLowHpBoost();

    bool lowHpBoostActive;
};
