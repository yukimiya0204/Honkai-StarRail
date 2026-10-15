#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/harmony/meshingCogsTables/MeshingCogsTables.h"
class MeshingCogs : public LightCone {
public:
    MeshingCogs(int rank);
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerHit(BattleContext& ctx, Enemy* enemy) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    
    MeshingCogsTables mTable;bool restoredThisTurn;
};
