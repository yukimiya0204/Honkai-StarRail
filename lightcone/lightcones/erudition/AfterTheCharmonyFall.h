#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/afterTheCharmonyFallTables/AfterTheCharmonyFallTables.h"
class AfterTheCharmonyFall : public Lightcone {
public:
    AfterTheCharmonyFall(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    AfterTheCharmonyFallTables mTable;
};