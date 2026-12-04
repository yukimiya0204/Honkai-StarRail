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
    void onEquip(CharacterID characterId) override;
    void onInspectEnemy(Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
private:
    
    ASecretVowTables mTable;
    bool isTargetHpHigher(Enemy* enemy) const;
    BuffEntry dmgAllBuff;
    bool conditionalDmgApplied;
};