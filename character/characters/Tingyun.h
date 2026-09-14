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

    float onSkillAdditional(Enemy& target, BattleContext& ctx, float currentDmg);
private:

    float BasicTrajectoryTable() const;
    float SkillAttackTrajectoryTable()const;
    float SkillAttackLimitTrajectoryTable() const;
    float SkillAdditionalTrajectoryTable() const;
    float UltTrajectoryTable() const;
    float GiftTrajectoryTable() const;

    float clampSkillAttack(Character& target, BuffEntry* buff, BattleContext& ctx);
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