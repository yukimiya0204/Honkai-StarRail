#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/weAreWildfireTables/WeAreWildfireTables.h"
//@class : WeAreWildfire :
//
//@class : detail
// @@
//
//@class public

class WeAreWildfire : public Lightcone {
public:
    WeAreWildfire(int rank);
    void onBattleStart(CharacterID characterId) override;
private:

    WeAreWildfireTables mTable;
};