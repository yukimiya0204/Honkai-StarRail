#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/indeliblePromiseTables/IndeliblePromiseTables.h"
class IndeliblePromise : public lightcone {
public:
    IndeliblePromise(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    IndeliblePromiseTables mTable;
};