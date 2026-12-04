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

    void onEquip(CharacterID characterId) override;

private:


    DataBankTables mTable;
};
