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
    void onEquip(CharacterID characterId) override;
    void onBattleStart(CharacterID characterId) override;
    void onTurnStart(CharacterID characterId) override;
private:
    
    UntoTomorrowsMorrowTables mTable;void applyDmgBoost();
};