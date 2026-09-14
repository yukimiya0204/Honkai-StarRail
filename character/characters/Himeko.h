#pragma once


#include <vector>
#include <string>
#include "../Character.h"
#include "../../enemy/Enemy.h"


class Himeko : public Character{
public:
    Himeko();
    ~Himeko() override;

    void useBasicAttack(Enemy& target, BattleContext& ctx, int select)                          override;
    void useSkill(Enemy& target, BattleContext& ctx, int select)                                override; 
    void useSkillToCharacter(Character& target, BattleContext& ctx, int select)                 override;
    void useUltimate(Enemy& target, BattleContext& ctx, int select)                             override;
    void useUltimateToCharacter(Character& target, BattleContext& ctx, int select)              override;
    void onBattleStart(BattleContext& ctx)                                                      override;
    void onAlive(BattleContext& ctx)                                                            override;
    void onDead(BattleContext& ctx)                                                             override;
    void onTurnStart(BattleContext& ctx)                                                        override;
    void onMyTurnStart(BattleContext& ctx)                                                      override;
    void onMyTurnEnd(BattleContext& ctx)                                                        override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                override;
    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select)                           override;
    void takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;
    
private:
    //姫子固有のステート
    int     trailblazingCharges; //炎核スタック(0 ~ 3)
    float     critAddedAdditional3;
    bool    canFollowUp;         //追撃可能フラグ

    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable(std::string damage)const;//single or multi
    float UltTrajectoryTable() const;
    float GiftTrajectoryTable() const;
    bool hasBurnOrHimekoDebuff(const Enemy& target) const;//追加能力２
    void HimekoAdditional1(Enemy& target);
    void applyAdditional3Boost();    // 追加能力３
    void removeAdditional3Boost(float added);  // 追加能力３
    bool isHpAbove80() const; // 追加能力３

    int BasicTrajectory;
    int SkillTrajectory_Main;
    int SkillTrajectory_Sub;
    int UltTrajectory;
    int GiftTrajectory;
    bool SecretTrajectory;

    int BasicAttackHitCount;
    int SkillHitCount_Main;
    int SkillHitCount_Sub;
    int UltHitCount;
    int TriggerFollowHitCount;


    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;

    
    
    void triggerFollowUp(Enemy& target, BattleContext& ctx, int select) ;
};