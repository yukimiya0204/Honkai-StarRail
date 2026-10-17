#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/underTheBlueSkyTables/UnderTheBlueSkyTables.h"
class UnderTheBlueSky : public Lightcone {
public:
    UnderTheBlueSky(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    UnderTheBlueSkyTables mTable;
};