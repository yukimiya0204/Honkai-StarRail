#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/raceToTheHorizonTables/RaceToTheHorizonTables.h"
class RaceToTheHorizon : public Lightcone {
public:
    RaceToTheHorizon(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    RaceToTheHorizonTables mTable;
};