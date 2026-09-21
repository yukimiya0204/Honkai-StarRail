#pragma once

#include "../../LightCone.h"

class NightOnTheMilkyWay : public LightCone {
public:
    NightOnTheMilkyWay(int rank);
   

    void onTurnStart(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onBreakEff(Character* character, BattleContext& ctx, Enemy* enemy) override;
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
