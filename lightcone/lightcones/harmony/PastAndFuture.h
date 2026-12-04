#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/harmony/pastAndFutureTables/PastAndFutureTables.h"
//@class : PastAndFuture :
//
//@class : detail
// @@
//
//@class public
// @func : onWarmerSkillEnd
// @func : getNextAlly

class PastAndFuture : public Lightcone {
public:
    PastAndFuture(int rank);
    void onWarmerSkillEnd(//@class : PastAndFuture :
//
//@class : detail
// @@
//
//@class public

BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    PastAndFutureTables mTable;Character* getNextAlly(BattleContext& ctx) const;
};