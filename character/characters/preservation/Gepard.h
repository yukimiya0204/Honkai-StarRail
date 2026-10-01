#pragma once

#include <vector>
#include <string>

#include "../../Character.h"
#include "../../../enemy/Enemy.h"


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
    void onMyTurnStart(BattleContext& ctx)                                                      override;
    void onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                                        override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                override;
    //characters.cppで記述する処理
    void onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                 override;
    void onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)              override;
    void onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)       override;
    void onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)         override;
    void onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)             override;
    void onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)               override;
    void onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)   override;
    void onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)          override;
    void onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)            override;
    void onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)   override;
    void onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)         override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)      override;
    void onCriticalHit(Enemy& target, BattleContext& ctx)                                       override;
    void onWarmerCriticalHit(Enemy& target, BattleContext& ctx)                                 override;
    void onHealStart(Character& target, BattleContext& ctx)                                     override;
    void onHealEnd(Character& target, BattleContext& ctx)                                       override;
    void onHealedStart(Character& target, BattleContext& ctx)                                   override;
    void onHealedEnd(Character& target, BattleContext& ctx)                                     override;
    void onOutSiderHealStart(Character& target, BattleContext& ctx)                             override;
    void onOutSiderHealEnd(Character& target, BattleContext& ctx)                               override;
    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select)                           override;
    //敵のtakeDamageの中に記述する処理
    void onEnemyKilled(Enemy& target, BattleContext& ctx, int select)                           override;
    void takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;

    
private:
    //スキルのシールド所持ターンは後
    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable()const;
    float SkillAdditionalDamageTrajectoryTable() const;
    float UltDefenseTrajectoryTable() const;
    float UltDefenseValueTrajectoryTable() const;
    float GiftTrajectoryTable() const;
    void applySkillDebuffs(BattleContext& ctx, Enemy& target);
    void applyUltimateShieldBuff(BattleContext& ctx, Character& target);
    float skillBaseHitRate;
    void applyGiftForDeath(BattleContext& ctx);
    bool canApplyGiftForDeath;
    
    //追加能力1 敵に狙われやすくなる 後
    void applyAdditional1(BattleContext& ctx);
    //追加能力2 天賦の能力を発動したときにEPを全回復する
    void applyAdditional2(BattleContext& ctx);
    //追加能力3 攻撃力を自身の防御力を参照してup
    void applyAdditional3(BattleContext& ctx);

    float additional3AtkBoost;
   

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