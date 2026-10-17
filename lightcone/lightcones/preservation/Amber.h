#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/preservation/amberTables/AmberTables.h"
class Amber : public LightCone {
public:
    Amber(int rank);

    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;

private:
    
    AmberTables mTable;void updateLowHpBoost(BattleContext& ctx);

    bool lowHpBoostActive;
};
