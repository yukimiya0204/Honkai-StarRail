#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/destruction/indeliblePromiseTables/IndeliblePromiseTables.h"
class IndeliblePromise : public LightCone {
public:
    IndeliblePromise(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    IndeliblePromiseTables mTable;
};