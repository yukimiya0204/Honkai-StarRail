#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/danceDanceDanceTables/DanceDanceDanceTables.h"
class DanceDanceDance : public LightCone {
public:
    DanceDanceDance(int rank);
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    DanceDanceDanceTables mTable;
};