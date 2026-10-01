#pragma once

#include <vector>
#include <string>

#include "../../Character.h"
#include "../../../enemy/Enemy.h"


class Tingyun : public Character{
public:
    Tingyun();
    ~Tingyun() override;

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

    float onSkillAdditional(Enemy& target, BattleContext& ctx, float currentDmg);
private:

    float BasicTrajectoryTable() const;
    float SkillAttackTrajectoryTable()const;
    float SkillAttackLimitTrajectoryTable() const;
    float SkillAdditionalTrajectoryTable() const;
    float UltTrajectoryTable() const;
    float GiftTrajectoryTable() const;

    float clampSkillAttack(Character& target, BattleContext& ctx);
    void applySkillAttack(Character& target, BattleContext& ctx);
    void removeSkillAttack(Character& target, BattleContext& ctx);
    void applyUltDmgBoostBuff(Character& target, BattleContext& ctx);
    float onGiftAdditionalDmg(Enemy& target, BattleContext& ctx, float currentDmg);


    //留晴 戦闘スキルを発動した時、停雲の速度+20%、1ターン継続。
    void applyAdditional1(BattleContext& ctx);
    //除災 通常攻撃の与ダメージ+40%。
    void applyAdditional2(BattleContext& ctx);
    //亨通 停雲はターンが回ってきた時、EPを5回復する。
    void applyAdditional3();

    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;

    int BasicAttackHitCount;

    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;

    bool wasBasicAttack;
    bool isSkillActive;
};