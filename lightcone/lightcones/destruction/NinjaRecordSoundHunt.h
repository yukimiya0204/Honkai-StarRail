#pragma once

#include "..\..\LightCone.h"

class NinjaRecordSoundHunt : public LightCone {
public:
    NinjaRecordSoundHunt(int rank);

    void onEquip(BattleContext& ctx) override;
    void onWarmerHit(BattleContext& ctx, Enemy* enemy) override;
    void onHealEnd(Character* target, BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    void applyCritDmgBuff(BattleContext& ctx);
    float getHpRate() const;
    float getCritDmgBoost() const;
    bool available = true;
    int currentTurn;
    int necessaryTurn;
};