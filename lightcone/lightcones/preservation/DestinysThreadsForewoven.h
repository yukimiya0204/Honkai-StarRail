#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/destinysThreadsForewovenTables/DestinysThreadsForewovenTables.h"
class DestinysThreadsForewoven : public LightCone {
public:
    DestinysThreadsForewoven(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:

    DestinysThreadsForewovenTables mTable;
};