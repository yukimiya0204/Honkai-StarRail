#pragma once

#include "../../LightCone.h"

class WoofWalkTime : public LightCone {
public:
    WoofWalkTime(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onDoT(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onDoTEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getAtkBoost() const;
    float getDmgBoost() const;
    BuffEntry dmgAllBuff;
    bool isDmgBuffActive;
};