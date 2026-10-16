#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/abundance/untoTomorrowsMorrowTables/UntoTomorrowsMorrowTables.h"
class UntoTomorrowsMorrow : public LightCone {
public:
    UntoTomorrowsMorrow(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    UntoTomorrowsMorrowTables mTable;void applyDmgBoost(BattleContext& ctx);
};