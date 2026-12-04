#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/dataBankTables/DataBankTables.h"
//@class : DataBank :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class DataBank : public Lightcone {
public:
    DataBank(int rank);

    void onEquip(BattleContext& ctx, Cha//@class : DataBank :
//
//@class : detail
// @@
//
//@class public

racterID characterId) override;

private:


    DataBankTables mTable;
};
