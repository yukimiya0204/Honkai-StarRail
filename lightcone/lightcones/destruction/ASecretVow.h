#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/aSecretVowTables/ASecretVowTables.h"
//@class : ASecretVow :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : isTargetHpHigher

class ASecretVow : public Lightcone {
public:
    ASecretVow(int rank);
    void onEquip(BattleContext& ct//@class : ASecretVow :
//
//@class : detail
// @@
//
//@class public

x, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    ASecretVowTables mTable;
    bool isTargetHpHigher(BattleContext& ctx, Enemy* enemy) const;
    BuffEntry dmgAllBuff;
    bool conditionalDmgApplied;
};