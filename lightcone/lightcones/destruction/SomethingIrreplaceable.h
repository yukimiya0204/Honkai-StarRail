#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/somethingIrreplaceableTables/SomethingIrreplaceableTables.h"
class SomethingIrreplaceable : public LightCone {
public:
    SomethingIrreplaceable(int rank);
   

    void onEquip(BattleContext& ctx, CharacterID characterId)    override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;

private:

    
    SomethingIrreplaceableTables mTable;void applyAttackBoostBuff(BattleContext& ctx);


    bool buffOn;

};
