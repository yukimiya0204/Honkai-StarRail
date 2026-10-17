#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/parameters/liglightconeameters/erudition/theGreatCosmicEnterpriseTables/TheGreatCosmicEnterpriseTables.h"
class TheGreatCosmicEnterprise : public LightCone {
public:
    TheGreatCosmicEnterprise(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:    
    
    TheGreatCosmicEnterpriseTables mTable;BuffEntry allDmgBuff;
};