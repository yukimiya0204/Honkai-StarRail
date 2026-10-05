#pragma once

#include "..\..\LightCone.h"

class MeshingCogs : public LightCone {
public:
    MeshingCogs(int rank);
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onWarmerHit(BattleContext& ctx, Enemy* enemy) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    float getEP() const;
    bool restoredThisTurn;
};
