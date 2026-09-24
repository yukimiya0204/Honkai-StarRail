#pragma once

#include "../../LightCone.h"

class Fermata : public LightCone {
public:
    Fermata(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onDoT(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onDoTEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getBreakEffectBoost() const;
    float getDmgBoost() const;
    void checkBuff(Character* character, BattleContext& ctx, Enemy* enemy);
    void checkBuffEnd(Character* character, BattleContext& ctx, Enemy* enemy);
    BuffEntry buff;
    bool isActivated = false;
};