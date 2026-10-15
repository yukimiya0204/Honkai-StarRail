#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/abundance/untoTomorrowsMorrowTables/UntoTomorrowsMorrowTables.h"
class UntoTomorrowsMorrow : public LightCone {
public:
    UntoTomorrowsMorrow(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    
    UntoTomorrowsMorrowTables mTable;void applyDmgBoost(BattleContext& ctx);
};