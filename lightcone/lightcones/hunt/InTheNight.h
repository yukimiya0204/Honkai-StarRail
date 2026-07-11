// include/lightcone/lightcones/InTheNight.h
#pragma once

#include "../../LightCone.h"

class InTheNight : public LightCone {
public:
    InTheNight(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    void onEquip(Character* character)    override;
    void onBasicAttack(Character* character, std::vector<Enemy*>& enemies)    override;
    void onSkill(Character* character, std::vector<Enemy*>& enemies)    override;
    void onUltimate(Character* character, std::vector<Enemy*>& enemies)    override;
    void onUltimateEnd(Character* character, std::vector<Enemy*>& enemies)    override;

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