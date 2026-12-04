#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/preservation/amberTables/AmberTables.h"
//@class : Amber :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : updateLowHpBoost

class Amber : public Lightcone {
public:
    Amber(int rank);

    void onEquip(BattleContext& ctx, CharacterID ch//@class : Amber :
//
//@class : detail
// @@
//
//@class public

aracterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;

private:
    
    AmberTables mTable;void updateLowHpBoost(BattleContext& ctx);

    bool lowHpBoostActive;
};
