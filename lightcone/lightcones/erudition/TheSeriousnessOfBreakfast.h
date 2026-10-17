#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/theSeriousnessOfBreakfastTables/TheSeriousnessOfBreakfastTables.h"
class TheSeriousnessOfBreakfast : public lightcone {
public:
    TheSeriousnessOfBreakfast(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    TheSeriousnessOfBreakfastTables mTable;
};