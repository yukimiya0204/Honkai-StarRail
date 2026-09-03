#pragma once

#include "../../LightCone.h"

class NightOnTheMilkyWay : public LightCone {
public:
    NightOnTheMilkyWay(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    //void onEquip(Character* character)    override;
    //void onBasicAttack(Character* character, BattleContext& ctx) override;
    //void onBasicAttackEnd(Character* character, BattleContext& ctx) override;
    //void onSkill(Character* character, BattleContext& ctx)    override;
    //void onSkillEnd(Character* character, BattleContext& ctx)    override;
    //void onUltimate(Character* character, BattleContext& ctx)    override;
    //void onUltimateEnd(Character* character, BattleContext& ctx)    override;
    void onTurnStart(Character* character, BattleContext& ctx)    override;
    //void onTurnEnd(Character* character, BattleContext& ctx)    override;
    void onBreakEff(Character* character, BattleContext& ctx)      override;
    void DebugPrintBefore(Character* character) override;
    void DebugPrintAfter(Character* character) override;
private:
    float getDmgBoost() const;   // 重層数に応じたブースト値
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値
    int   NewStacks;   //新しい重層数
    int   CurrentStacks;//現在の重層数

    float AttackBoost;
    float DmgBoost;
};
