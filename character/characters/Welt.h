#pragma once 

#include <vector>
#include <string>

#include "../Character.h"
#include "../../enemy/Enemy.h"

class Welt : public Character
{
public: 

    Welt();
    ~Welt() override;
        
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

    void onUltWeightlessDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力デバフ時の処理
    void applyAdditional1(std::vector<Enemy*>& target, Character& character, BattleContext& ctx); //追加能力1
private:
    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable()const;
    float SkillSpdDownTrajectoryTable()const;

    float UltTrajectoryTable() const;
    float UltActionPointDownTrajectoryTable() const;
    float UltSpdDownTrajectoryTable() const;

    float GiftTrajectoryTable() const;

    void applySkillSpdDownDebuff(Enemy& target, BattleContext& ctx); //スキルの行動遅延
    void applyImprisonedDebuff(Enemy& target, BattleContext& ctx); //封印の行動不能
    void applyUltSpdDownDebuff(Enemy& target, BattleContext& ctx); //ウルトの行動遅延
    void applyUltActionPointDebuff(Enemy& target, BattleContext& ctx); //ウルトの行動ポイント減少
    void applyUltWeightlessDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力
    void applyGiftWeightlessSpdDownDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力行動遅延
    void applyGiftWeightlessDefDownDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力防御低下
    float applyGiftWeightlessAdditionalDmg_calc(Enemy& target, BattleContext& ctx, float currentDmg); //ウルトの無重力付加ダメージ

    
    void applyAdditional1GainEp(BattleContext& ctx); //追加能力1のEP獲得
    float applyAdditional2AdditionalDmg(Enemy& target, BattleContext& ctx, std::string trajectoryType, float currentDmg);//付加ダメージ
    void applyAdditional3(BattleContext& ctx); //追加能力3
    void applyAdditional3Effect(float changeEffectHitToAtk, BattleContext& ctx); //追加能力3の効果
    void applyAdditional3GainEp(Enemy& target, BattleContext& ctx); //追加能力3のEP獲得
    float ultBaseHitRate;
    float ultWeightlessRateByAttack;
    float additional1DmgBoost;
    int additional1MaxStack;

    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;

    float Additional2MultiplierForBasic;
    float Additional2MultiplierForSkill;

    float Additional3EffectHitLimit;
    float Additional3AtkBoost;
    int Additional3MaxStack;
    float Additional3OverFlowStep;

    int BasicAttackHitCount;
    int SkillHitCount;
    int UltHitCount;
       
};