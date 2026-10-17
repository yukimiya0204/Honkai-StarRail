#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/theSeriousnessOfBreakfastTables/TheSeriousnessOfBreakfastTables.h"
class TheSeriousnessOfBreakfast : public LightCone {
public:
    TheSeriousnessOfBreakfast(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    TheSeriousnessOfBreakfastTables mTable;
};