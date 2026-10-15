#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/nihility/loopTables/LoopTables.h"
class Loop : public LightCone {
public:
    Loop(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* target) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* target) override;
private:
    
    LoopTables mTable;bool InspectBoosted;
    BuffEntry buff;
};
