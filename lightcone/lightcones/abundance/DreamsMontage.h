#pragma once

#include "..\..\LightCone.h"

class DreamsMontage : public LightCone {
public:
    DreamsMontage(int rank);
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) override;
private:    
    float getSpdRate() const;
    float getEP() const;
    int getAbleCount() const;
    int ableCount;
};