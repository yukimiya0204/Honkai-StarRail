#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/somethingIrreplaceableTables/SomethingIrreplaceableTables.h"
class SomethingIrreplaceable : public LightCone {
public:
    SomethingIrreplaceable(int rank);
   

    void onEquip(BattleContext& ctx)    override;
    void onTurnStart(BattleContext& ctx) override;
    void onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onHit(BattleContext& ctx, Enemy* enemy) override;

private:

    
    SomethingIrreplaceableTables mTable;void applyAttackBoostBuff(BattleContext& ctx);


    bool buffOn;

};
