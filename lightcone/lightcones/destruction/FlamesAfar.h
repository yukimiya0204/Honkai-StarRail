#pragma once

#include "../../LightCone.h"

class FlamesAfar : public LightCone {
public:
    FlamesAfar(int rank);
    void onWarmerHit(BattleContext& ctx, Enemy* enemy) override;
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    float getDmgBoost() const;
    bool available;
    float healRate;
    float threshold;
    int currentHp;
    int necessaryTurn;
    int currentTurn;
};