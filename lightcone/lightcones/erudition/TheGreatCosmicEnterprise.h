#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/erudition/theGreatCosmicEnterpriseTables/TheGreatCosmicEnterpriseTables.h"
//@class : TheGreatCosmicEnterprise :
//
//@class : detail
// @@
//
//@class public
// @func : erprise

class TheGreatCosmicEnterprise : public Lightcone {
public:
    TheGreatCosmicEnterprise(int rank);
    void onEquip(CharacterID characterId) override;
    void onInspectEnemy(Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
private:    
    
    TheGreatCosmicEnterpriseTables mTable;BuffEntry allDmgBuff;
};