#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/sagacityTables/SagacityTables.h"
class Sagacity : public Lightcone {
public:
    Sagacity(int rank);
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    SagacityTables mTable;
};
