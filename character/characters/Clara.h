#pragma once 

#include <vector>
#include <string>

#include "../Character.h"
#include "../../enemy/Enemy.h"

class Clara : public Character{
public: 
    
        Clara();
        ~Clara() override;
            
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
    float SkillSvargTrajectoryTable()const;
    float UltDmgReduceTrajectoryTable() const;
    float UltSvargTrajectoryTable() const;
    float GiftTrajectoryTable() const;

    void applyUltDmgMigrationBuff();
    void applyUltAggroUpBuff();
    void applyTalentDmgMigrationBuff();
    void applyCounterAttackStackBuff();
    void applyCounterAttackBuff(Enemy& target);
    void applyAdditional3Buff();
    void useCounterAttack(Enemy& target, BattleContext& ctx);
    void useCounterAttackByStack(Enemy& target, BattleContext& ctx, BuffEntry& buff);
        

    int BasicTrajectory;
    int SkillTrajectory;
    int SkillSvargTrajectory;
    int UltDmgReduceTrajectory;
    int UltSvargTrajectory;
    int GiftTrajectory;
    float CounterAttackDamageMultiplier; // 反撃ダメージ倍率 この倍率は一定であり、追加能力の3である。
    //秘技
    bool SecretTrajectory;


    int BasicAttackHitCount;
    int SkillHitCount;
       
};