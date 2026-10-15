#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/destruction/underTheBlueSkyTables/UnderTheBlueSkyTables.h"
class UnderTheBlueSky : public LightCone {
public:
    UnderTheBlueSky(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    UnderTheBlueSkyTables mTable;
};