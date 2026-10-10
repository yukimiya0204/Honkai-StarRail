// include/lightcone/lightcones/InTheNight.h
#pragma once

#include "..\..\LightCone.h"

class InTheNight : public LightCone {
public:
    InTheNight(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    void onEquip(BattleContext& ctx)    override;
    void onBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;

private:
    float getDmgBoost() const;   // 重層数に応じたブースト値
    float getCritRateBoost() const; //重層数に応じたCritRate値
    float getCritDmgBoost() const;
    int   NewStacks;   //新しい重層数
    int   CurrentStacks;//現在の重層数

    float basicAttackBoost;
    float skillAttackBoost;
    float ultCritDmgBoost;

};