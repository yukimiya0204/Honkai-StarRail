#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/heyOverHereTables/HeyOverHereTables.h"
class HeyOverHere : public LightCone {
public:
    HeyOverHere(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    HeyOverHereTables mTable;
};