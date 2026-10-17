#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/plightcone/lightconeParameters/harmony/meshingCogsTables/MeshingCogsTables.h"
class MeshingCogs : public LightCone {
public:
    MeshingCogs(int rank);
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    MeshingCogsTables mTable;bool restoredThisTurn;
};
