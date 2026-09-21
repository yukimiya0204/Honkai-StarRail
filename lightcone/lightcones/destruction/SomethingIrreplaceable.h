#pragma once

#include "../../LightCone.h"

class SomethingIrreplaceable : public LightCone {
public:
    SomethingIrreplaceable(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    void onEquip(Character* character)    override;
    //void onBasicAttack(Character* character, BattleContext& ctx) override;
    //void onBasicAttackEnd(Character* character, BattleContext& ctx) override;
    //void onSkill(Character* character, BattleContext& ctx)    override;
    //void onSkillEnd(Character* character, BattleContext& ctx)    override;
    //void onUltimate(Character* character, BattleContext& ctx)    override;
    //void onUltimateEnd(Character* character, BattleContext& ctx)    override;
    void onTurnStart(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    //void onTurnEnd(Character* character, BattleContext& ctx)    override;
    void onKill(Character* character, BattleContext& ctx) override;
    void onHit(Character* character, BattleContext& ctx, Enemy* enemy) override;

private:
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値
    float getHpBoost() const;   // 重層数に応じたHP回復量
    float getDmgBoost() const; //重層数に応じた与ダメブースト値

    void applyAttackBoostBuff(Character* character, BattleContext& ctx);

    float AttackBoost;
    float DmgBoost;
    float HpHeal;

    bool buffOn;

    int New_CurrentHp;
};
