#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/hunt/finalVictorTables/FinalVictorTables.h"
class FinalVictor : public Lightcone {
public:
    FinalVictor(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, CharacterID characterId) override;
private:
    
    FinalVictorTables mTable;bool isCritOnAttack = false;
};