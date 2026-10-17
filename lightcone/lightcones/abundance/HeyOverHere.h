#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/heyOverHereTables/HeyOverHereTables.h"
class HeyOverHere : public LightCone {
public:
    HeyOverHere(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    HeyOverHereTables mTable;
};