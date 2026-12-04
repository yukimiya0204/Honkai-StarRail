#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/nihility/boundlessChoreoTables/BoundlessChoreoTables.h"
//@class : BoundlessChoreo :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class BoundlessChoreo : public Lightcone {
public:
    BoundlessChoreo(int rank);
    void onEquip(CharacterID characterId) override;
    void onInspectEnemy(Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
private:
    
    BoundlessChoreoTables mTable;bool isActivated = false;
};