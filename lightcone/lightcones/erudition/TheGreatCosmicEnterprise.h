#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/erudition/theGreatCosmicEnterpriseTables/TheGreatCosmicEnterpriseTables.h"
class TheGreatCosmicEnterprise : public Lightcone {
public:
    TheGreatCosmicEnterprise(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:    
    
    TheGreatCosmicEnterpriseTables mTable;BuffEntry allDmgBuff;
};