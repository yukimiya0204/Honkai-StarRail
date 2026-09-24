#pragma once

#include "../../LightCone.h"

class FlamesAfar : public LightCone {
public:
    FlamesAfar(int rank);
    void onWarmerHit(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onEquip(Character* character) override;
    void onMyTurnStart(Character* character, BattleContext& ctx) override;
private:
    float getHealRate() const;
    float getDmgBoost() const;
    bool available;
    float healRate;
    float threshold;
    int currentHp;
    int necessaryTurn;
    int currentTurn;
};