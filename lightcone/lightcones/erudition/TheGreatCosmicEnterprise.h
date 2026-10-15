#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/erudition/theGreatCosmicEnterpriseTables/TheGreatCosmicEnterpriseTables.h"
class TheGreatCosmicEnterprise : public LightCone {
public:
    TheGreatCosmicEnterprise(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
private:    
    
    TheGreatCosmicEnterpriseTables mTable;BuffEntry allDmgBuff;
};