#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/defenseTables/DefenseTables.h"
//@class : Defense :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class Defense : public Lightcone {
public:
    Defense(int rank);
    void onEquip(BattleContext& ctx, Charac//@class : Defense :
//
//@class : detail
// @@
//
//@class public

terID characterId) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    DefenseTables mTable;
};
