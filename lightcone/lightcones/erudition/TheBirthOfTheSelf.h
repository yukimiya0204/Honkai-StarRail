#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/parametlightconeconeParameters/erudition/theBirthOfTheSelfTables/TheBirthOfTheSelfTables.h"
class TheBirthOfTheSelf : public LightCone {
public:
    TheBirthOfTheSelf(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    TheBirthOfTheSelfTables mTable;bool isActivated;
};