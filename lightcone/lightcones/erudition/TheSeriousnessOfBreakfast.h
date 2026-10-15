#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/theSeriousnessOfBreakfastTables/TheSeriousnessOfBreakfastTables.h"
class TheSeriousnessOfBreakfast : public LightCone {
public:
    TheSeriousnessOfBreakfast(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    TheSeriousnessOfBreakfastTables mTable;
};