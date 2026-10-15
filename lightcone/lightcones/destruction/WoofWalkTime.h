#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/woofWalkTimeTables/WoofWalkTimeTables.h"
class WoofWalkTime : public LightCone {
public:
    WoofWalkTime(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
    void onDoT(BattleContext& ctx, Enemy* enemy) override;
    void onDoTEnd(BattleContext& ctx, Enemy* enemy) override;
private:
    
    WoofWalkTimeTables mTable;BuffEntry dmgAllBuff;
    bool isDmgBuffActive;
};