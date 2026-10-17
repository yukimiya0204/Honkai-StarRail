#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/defenseTables/DefenseTables.h"
class Defense : public LightCone {
public:
    Defense(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    DefenseTables mTable;
};
