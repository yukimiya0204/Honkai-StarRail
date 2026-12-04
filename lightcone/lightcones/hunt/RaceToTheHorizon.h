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
    void onEqui//@class : RaceToTheHorizon :
//
//@class : detail
// @@
//
//@class public

p(BattleContext& ctx, CharacterID characterId) override;
    void onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    RaceToTheHorizonTables mTable;
};