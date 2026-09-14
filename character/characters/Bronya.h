#pragma once 

#include <vector>
#include <string>

#include "../Character.h"
#include "../../enemy/Enemy.h"

class Bronya : public Character
{
public: 

    Bronya();
    ~Bronya() override;
        
        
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
    float UltAtttackBoostTrajectoryTable() const;
    float UltCritDmgTrajectoryTable() const;
    float UltConstantCritDmgTrajectoryTable() const;
    float GiftTrajectoryTable() const;

    void applyBronyaAdditional1(Character& target, BattleContext& ctx);
    float applyBronyaAdditional2() const;
    void applyBronyaAdditional3(Character& target, BattleContext& ctx);
    void applySkillDefuseDebuff(Character& target, BattleContext& ctx);
    void applySkillActImmediatelyBuff(Character& target, BattleContext& ctx);
    void applySkillBuff(Character& target, BattleContext& ctx);
    void applyUltAttackBoostBuff(Character& target, BattleContext& ctx);
    void applyUltCritDamageBuff(Character& target, BattleContext& ctx);
    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;

    int BasicAttackHitCount;
       
    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;
};