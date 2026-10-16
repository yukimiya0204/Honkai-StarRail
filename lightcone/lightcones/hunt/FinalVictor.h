#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/finalVictorTables/FinalVictorTables.h"
class FinalVictor : public LightCone {
public:
    FinalVictor(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, CharacterID characterId) override;
private:
    
    FinalVictorTables mTable;bool isCritOnAttack = false;
};