#pragma once

#include <vector>
#include <string>

#include "../Character.h"
#include "../../enemy/Enemy.h"


class Tingyun : public Character{
public:
    Tingyun();
    ~Tingyun() override;

    void useBasicAttack(Enemy& target, BattleContext& ctx, int select)                          override;
    void useSkill(Enemy& target, BattleContext& ctx, int select)                                override; 
    void useSkillToCharacter(Character& target, BattleContext& ctx, int select)                 override;
    void useSkillByAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)         ;
    void useSkillByAttackZero(Enemy& target, BattleContext& ctx, int select)                    ;
    void useSkillByAttackMin(Enemy& target, BattleContext& ctx, int select)                     ;
    void useUltimate(Enemy& target, BattleContext& ctx, int select)                             override;
    void useUltimateToCharacter(Character& target, BattleContext& ctx, int select)              override;
    void onBattleStart(BattleContext& ctx)                                                      override;
    void onAlive(BattleContext& ctx)                                                            override;
    void onDead(BattleContext& ctx)                                                             override;
    void onTurnStart(BattleContext& ctx)                                                        override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                override;
    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select)                           override;
    void takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;
private:

    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable()const;
    float SkillAttackTrajectoryTable() const;
    float UltTrajectoryTable() const;
    float GiftTrajectoryTable() const;

    

    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;

    int BasicAttackHitCount;

    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;
};