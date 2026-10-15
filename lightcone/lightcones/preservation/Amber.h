#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/preservation/amberTables/AmberTables.h"
class Amber : public LightCone {
public:
    Amber(int rank);

    void onEquip(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;

private:
    
    AmberTables mTable;void updateLowHpBoost(BattleContext& ctx);

    bool lowHpBoostActive;
};
