#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/erudition/theDayTheCosmosFellTables/TheDayTheCosmosFellTables.h"
class TheDayTheCosmosFell : public LightCone {
public:
    TheDayTheCosmosFell(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    TheDayTheCosmosFellTables mTable;bool hasMatchingWeakness(BattleContext& ctx, Enemy* enemy) const;
};