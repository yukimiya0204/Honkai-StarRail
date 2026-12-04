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
    SomethingIrreplaceable(int rank);
   

    void onEquip(CharacterID characterId)    override;
    void onTurnStart(CharacterID characterId) override;
    void onKill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onHit(Enemy* enemy, CharacterID characterId) override;

private:

    SomethingIrreplaceableTables mTable;
    void applyAttackBoostBuff();

    bool buffOn;

};
