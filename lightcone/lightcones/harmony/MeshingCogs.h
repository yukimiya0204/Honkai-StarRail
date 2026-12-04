#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/harmony/meshingCogsTables/MeshingCogsTables.h"
//@class : MeshingCogs :
//
//@class : detail
// @@
//
//@class public
// @func : onWarmerAttackEnd

class MeshingCogs : public Lightcone {
public:
    MeshingCogs(int rank);
    void onWarmerAttackEnd(BattleC//@class : MeshingCogs :
//
//@class : detail
// @@
//
//@class public

ontext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    MeshingCogsTables mTable;bool restoredThisTurn;
};
