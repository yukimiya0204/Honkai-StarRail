#pragma once

#include "../../LightCone.h"

class Cornucopia : public LightCone {
public:
    Cornucopia(int rank);

    // スキル・奥義使用時に治療量をブースト
    void onSkill(Character* character, BattleContext& ctx)    override;
    void onUltimate(Character* character, BattleContext& ctx)    override;

private:
    float getHealingBoost() const; //重層数に応じた治療量ブースト値

    void applyHealingBoostBuff(Character* character, BattleContext& ctx);

    float HealingBoost;
};
