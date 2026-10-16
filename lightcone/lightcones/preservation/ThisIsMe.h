#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/preservation/thisIsMeTables/ThisIsMeTables.h"
class ThisIsMe : public LightCone {
public:
    ThisIsMe(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
    float getAdditiveValue(BattleContext& ctx, Unit_ID enemy_id);

private:
    
    ThisIsMeTables mTable;std::vector<Unit_ID> activatedEnemies;
};