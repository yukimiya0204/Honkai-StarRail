#pragma once

#include "../../LightCone.h"

class DreamsMontage : public LightCone {
public:
    DreamsMontage(int rank);
    void onEquip(Character* character) override;
    void onMyTurnStart(Character* character, BattleContext& ctx) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getSpdRate() const;
    float getEP() const;
    int getAbleCount() const;
    int ableCount;
};