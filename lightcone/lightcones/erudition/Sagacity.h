#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/sagacityTables/SagacityTables.h"
class Sagacity : public LightCone {
public:
    Sagacity(int rank);
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    SagacityTables mTable;
};
