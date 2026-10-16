#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/dataBankTables/DataBankTables.h"
class DataBank : public LightCone {
public:
    DataBank(int rank);

    void onEquip(BattleContext& ctx, CharacterID characterId) override;

private:


    DataBankTables mTable;
};
