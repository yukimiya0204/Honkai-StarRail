#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/sharedFeelingTables/SharedFeelingTables.h"
//@class : SharedFeeling :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class SharedFeeling : public Lightcone {
public:
    SharedFeeling(int rank);
    void onEquip(Battl//@class : SharedFeeling :
//
//@class : detail
// @@
//
//@class public

eContext& ctx, CharacterID characterId) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    SharedFeelingTables mTable;
};