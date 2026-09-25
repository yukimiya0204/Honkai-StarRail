#pragma once 

#include <vector>
#include <string>

#include "../Character.h"
#include "../../enemy/Enemy.h"

class Yanqing : public Character
{
public: 

    Yanqing();
    ~Yanqing() override;
        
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
    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable()const;
    float UltTrajectoryTable() const;
    float UltCritDmgTrajctoryTable() const ;
    float GiftCritRateTrajectoryTable() const;
    float GiftCritDmgTrajectoryTable() const;
    float GiftFixedRateTrajectoryTable() const;
    float GiftFollowUpTrajectoryTable() const;
    float GiftAdditionalTrajectoryTable() const;

    void applyGiftBuffBySkill();
    void applyUltCritRateBuff();
    void applyUltCritDmgBuff();
    void applyGiftCritRateBuff();
    void applyGiftCritDmgBuff();
    float applyGift(float currentDmg, Enemy& target, BattleContext& ctx);
    float applyGiftFollowUpAttack(float currentDmg,Enemy& target, BattleContext& ctx);
    void applyGiftFrozenDebuff(Enemy& target, BattleContext& ctx);
    void resetBuffOnHit();

    void applyAdditional1(Enemy& target, BattleContext& ctx);
    void applyAdditional2();
    void applyAdditional3();

    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;

    float ultCritRate = 0.60f;
    float giftBaseRate = 0.65f;
    float additional1Rate = 0.30f;
    
    int BasicAttackHitCount;
    int SkillHitCount;
    int FollowUpHitCount;

    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;
       
};

//メモ
/*
天賦の追加攻撃の判定が味方全員か本人だけか
天賦の能力がすべてスキルのバフ依存なるか確認する
*/