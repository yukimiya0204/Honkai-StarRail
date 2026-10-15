#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/nihility/fermataTables/FermataTables.h"
class Fermata : public LightCone {
public:
    Fermata(int rank);
    void onEquip(BattleContext& ctx) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
    void onDoT(BattleContext& ctx, Enemy* enemy) override;
    void onDoTEnd(BattleContext& ctx, Enemy* enemy) override;
private:
    
    FermataTables mTable;void checkBuff(BattleContext& ctx, Enemy* enemy);
    void checkBuffEnd(BattleContext& ctx, Enemy* enemy);
    BuffEntry buff;
    bool isActivated = false;
};