#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/nihility/eyesOfThePreyTables/EyesOfThePreyTables.h"
//@class : EyesOfThePrey :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class EyesOfThePrey : public Lightcone {
public:
    EyesOfThePrey(int rank);
    void onEquip(CharacterID characterId) override;
private:

    EyesOfThePreyTables mTable;
};