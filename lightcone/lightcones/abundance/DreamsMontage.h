#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/dreamsMontageTables/DreamsMontageTables.h"
class DreamsMontage : public LightCone {
public:
    DreamsMontage(int rank);
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
private:    

    DreamsMontageTables mTable;
};