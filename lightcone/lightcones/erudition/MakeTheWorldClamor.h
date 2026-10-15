#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/makeTheWorldClamorTables/MakeTheWorldClamorTables.h"
class MakeTheWorldClamor : public LightCone {
public:
    MakeTheWorldClamor(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
private:

    MakeTheWorldClamorTables mTable;
};