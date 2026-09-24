#pragma once

#include "../../LightCone.h"

class NinjaRecordSoundHunt : public LightCone {
public:
    NinjaRecordSoundHunt(int rank);

    void onEquip(Character* character) override;
    void onWarmerHit(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onHealEnd(Character* character, Character* target, BattleContext& ctx) override;
    void onMyTurnStart(Character* character, BattleContext& ctx) override;
private:
    void applyCritDmgBuff(Character* character, BattleContext& ctx);
    float getHpRate() const;
    float getCritDmgBoost() const;
    bool available = true;
    int currentTurn;
    int necessaryTurn;
};