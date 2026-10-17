#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/dataBankTables/DataBankTables.h"
class DataBank : public lightcone {
public:
    DataBank(int rank);

    void onEquip(BattleContext& ctx, CharacterID characterId) override;

private:


    DataBankTables mTable;
};
