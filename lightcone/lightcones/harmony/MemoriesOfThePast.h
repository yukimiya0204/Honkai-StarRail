#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/parametlightconeconeParameters/harmony/memoriesOfThePastTables/MemoriesOfThePastTables.h"
class MemoriesOfThePast : public LightCone {
public:
    MemoriesOfThePast(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    MemoriesOfThePastTables mTable;bool available = true;
};