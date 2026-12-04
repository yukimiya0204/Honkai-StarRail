#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/raceToTheHorizonTables/RaceToTheHorizonTables.h"
//@class : RaceToTheHorizon :
//
//@class : detail
// @@
//
//@class public

class RaceToTheHorizon : public Lightcone {
public:
    RaceToTheHorizon(int rank);
    void onEquip(CharacterID characterId) override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    RaceToTheHorizonTables mTable;
};