#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/aSecretVowTables/ASecretVowTables.h"
class ASecretVow : public LightCone {
public:
    ASecretVow(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    ASecretVowTables mTable;bool isTargetHpHigher(BattleContext& ctx, Enemy* enemy) const;
    BuffEntry dmgAllBuff;
    bool conditionalDmgApplied;
};