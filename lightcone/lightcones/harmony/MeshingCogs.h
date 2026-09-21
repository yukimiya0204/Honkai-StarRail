#pragma once

#include "../../LightCone.h"

class MeshingCogs : public LightCone {
public:
    MeshingCogs(int rank);
    void onAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onHit(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onMyTurnStart(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getEP() const;
    bool restoredThisTurn;
};
