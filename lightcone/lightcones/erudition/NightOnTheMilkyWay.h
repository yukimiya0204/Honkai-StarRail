#pragma once

#include "..\..\LightCone.h"

class NightOnTheMilkyWay : public LightCone {
public:
    NightOnTheMilkyWay(int rank);
   

    void onTurnStart(BattleContext& ctx) override;
    void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void DebugPrintBefore(BattleContext& ctx) override;
    void DebugPrintAfter(BattleContext& ctx) override;
private:
    float getDmgBoost() const;   // 重層数に応じたブースト値
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値
    int   NewStacks;   //新しい重層数
    int   CurrentStacks;//現在の重層数

    float AttackBoost;
    float DmgBoost;
};
