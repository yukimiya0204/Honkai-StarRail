#pragma once

#include "../../LightCone.h"

class Cornucopia : public LightCone {
public:
    Cornucopia(int rank);

    // スキル・奥義使用時に治療量をブースト
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)       override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)    override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)    override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)    override;
private:
    float getHealingBoost() const; //重層数に応じた治療量ブースト値

    void applyHealingBoostBuff(BattleContext& ctx);
    void removeHealingBoostBuff(BattleContext& ctx);
    float HealingBoost;
};
