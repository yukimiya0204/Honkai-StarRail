#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/abundance/untoTomorrowsMorrowTables/UntoTomorrowsMorrowTables.h"
//@class : UntoTomorrowsMorrow :
//
//@class : detail
// @@
//
//@class public
// @func : applyDmgBoost

class UntoTomorrowsMorrow : public Lightcone {
public:
    UntoTomorrowsMorrow(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    UntoTomorrowsMorrowTables mTable;void applyDmgBoost(BattleContext& ctx);
};