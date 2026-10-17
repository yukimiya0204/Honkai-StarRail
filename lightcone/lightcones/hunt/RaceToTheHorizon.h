#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/hunt/raceToTheHorizonTables/RaceToTheHorizonTables.h"
class RaceToTheHorizon : public LightCone {
public:
    RaceToTheHorizon(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    RaceToTheHorizonTables mTable;
};