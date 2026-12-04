#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/somethingIrreplaceableTables/SomethingIrreplaceableTables.h"
//@class : SomethingIrreplaceable :
//
//@class : detail
// @@
//
//@class public
// @func : e
// @func : applyAttackBoostBuff

class SomethingIrreplaceable : public Lightcone {
public:
    SomethingIrreplaceabl//@class : SomethingIrreplaceable :
//
//@class : detail
// @@
//
//@class public

e(int rank);
   

    void onEquip(BattleContext& ctx, CharacterID characterId)    override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;

private:

    SomethingIrreplaceableTables mTable;
    void applyAttackBoostBuff(BattleContext& ctx);

    bool buffOn;

};
