#pragma once 

#include <vector>
#include <string>

#include "../Character.h"
#include "../../enemy/Enemy.h"

class Bailu : public Character
{
public: 

    Bailu();
    ~Bailu() override;
        
        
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
    
    void onUltHeal(Character& target, BuffEntry& buff, BattleContext& ctx);
    void applyGiftForDeath(Character& target, BattleContext& ctx);
    float healAmountByUltBuff(float maxHp) const;
    inline bool getGiftFlag() const { return canApplyGiftForDeath; }

private:
    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable()const;
    float SkillValueTrajectoryTable() const;
    float UltTrajectoryTable() const;
    float UltValueTrajectoryTable() const;
    float GiftTrajectoryTable() const;
    float GiftValueTrajectoryTable() const;
    float GiftForDeathTrajectoryTable() const;
    float GiftForDeathValueTrajectoryTable() const;
    
    void applyUltBuff(Character& target, BattleContext& ctx);

    void applyAdditional1(Character& target, BattleContext& ctx);
    int  getAdditional2() const;
    void applyAdditional3(Character& target, BattleContext& ctx);



    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;

    int SkillHitCount;
    float SkillHealMultiplier;

    bool canApplyGiftForDeath;

    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;
       
};