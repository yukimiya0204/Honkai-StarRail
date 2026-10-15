#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/defenseTables/DefenseTables.h"
class Defense : public LightCone {
public:
    Defense(int rank);
    void onEquip(BattleContext& ctx) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    DefenseTables mTable;
};
