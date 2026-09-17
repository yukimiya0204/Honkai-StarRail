#pragma once

#include <vector>
#include <string>

#include "../Character.h"
#include "../../enemy/Enemy.h"


class Gepard : public Character{
public:
    Gepard();
    ~Gepard() override;

    void useBasicAttack(Enemy& target, BattleContext& ctx, int select)                          override;
    void useSkill(Enemy& target, BattleContext& ctx, int select)                                override; 
    void useSkillToCharacter(Character& target, BattleContext& ctx, int select)                 override;
    void useUltimate(Enemy& target, BattleContext& ctx, int select)                             override;
    void useUltimateToCharacter(Character& target, BattleContext& ctx, int select)              override;
    void onBattleStart(BattleContext& ctx)                                                      override;
    void onAlive(BattleContext& ctx)                                                            override;
    void onDead(BattleContext& ctx)                                                             override;
    void onTurnStart(BattleContext& ctx)                                                        override;
    void onMyTurnStart(BattleContext& ctx)                                                override;
    void onMyTurnEnd(BattleContext& ctx)                                                  override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                override;
    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select)                           override;
    void takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;

    
private:

    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable()const;
    float SkillAdditionalDamageTrajectoryTable() const;
    float UltDefenseTrajectoryTable() const;
    float UltDefenseValueTrajectoryTable() const;
    float GiftTrajectoryTable() const;

    void applySkillDebuffs(BattleContext& ctx, Enemy& target);
    void applyUltimateShieldBuff(BattleContext& ctx, Character& target);
    float skillBaseHitRate; 
   

    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;

    int BasicAttackHitCount;
    int SkillHitCount;

    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;


};