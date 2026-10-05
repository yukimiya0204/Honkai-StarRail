#pragma once


#include <vector>
#include <string>
#include "..\..\..\Character.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\common\tables\trajectoryTables\destruction\BladeTables\BladeTables.h"


class Blade : public Character{
public:
    Blade();
    ~Blade() override;

    void useBasicAttack(Enemy& target, BattleContext& ctx, int select)                          override;
    void useSkill(Enemy& target, BattleContext& ctx, int select)                                override; 
    void useSkillToCharacter(Character& target, BattleContext& ctx, int select)                 override;
    void useUltimate(Enemy& target, BattleContext& ctx, int select)                             override;
    void useUltimateToCharacter(Character& target, BattleContext& ctx, int select)              override;
    //web.cppで記述
    void onBattleStart(BattleContext& ctx)                                                      override;
    void onAlive(BattleContext& ctx)                                                            override;
    void onDead(BattleContext& ctx)                                                             override;
    void onTurnStart(BattleContext& ctx)                                                        override;
    void onMyTurnStart(BattleContext& ctx)                                                      override;
    void onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                        override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                override;
    //characters.cppで記述
    void onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                            override;
    void onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                         override;
    void onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                  override;
    void onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                    override;
    void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                        override;
    void onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                          override;
    void onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)                          override;
    void onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)                            override;
    void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                     override;
    void onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                       override;
    void onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)                       override;
    void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)                         override;
    void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                    override;
    void onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                                 override;
    void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onCriticalHit(Enemy& target, BattleContext& ctx)                                       override;
    void onOwnCriticalHit(Enemy& target, BattleContext& ctx)                                    override;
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

    void onHellscapeBasicAttack(Enemy& target, BattleContext& ctx, int select)                          ;
    bool getIsHellscape() const { return isHellscape; }

    float ultHpAmount;
private:
    BladeTables mTable;

    void applyHpConsume(float rate);
    void applyHpPlus(float amount);
    void useNormalBasicAttack(Enemy& enemy, BattleContext& ctx, int select);
    void useEnhancedBasicAttack(Enemy& enmey, BattleContext& ctx, int select);
    void useFollowUpAttack(BattleContext& ctx);

    void applySkillDmgBoostBuff();
    void applyUltHpClear();
    void applyUltHalfHp();

    void applyAdditional2();
    float applyEpAdditional3();
    void applyGiftDmgBoostAdditional3();
    

    int BasicAttackHitCount;
    int BasicAttackMultiHitCount;
    int SkillHitCount;
    int FollowUpHitCount;


    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;

    float basicHpConsumeRate;
    float skillHpConsumeRate;
    float ultHpConsumeRate;


    float ultHpMaxRate;

    int giftStack;
    int giftMaxStack;
    bool canStack;
        

    bool isHellscape; //地獄変状態かどうか
};


// 9 / 28
/*
通常攻撃
    自身のHpを最大Hp10％消費して敵単体にダメージを与える。
    無限剣樹状態でのこの技での残りHPが０になるとき、確実に１残る。　この通常攻撃はSPを追加しない。
    （ＳＰを－１すること）
戦闘スキル
    自身のHpを最大Hp30%消費して特殊モード（無限剣樹）に入る。
    このとき戦闘スキルは発動できない。与ダメージup。通常攻撃が強化される。
    ３ターン継続
    敵に攻撃される確率が上がる。
    ＨＰが０になるとき１になる。
    また、戦闘スキルを発動したときこのターンは終了せずもう一度行動する。
必殺技
    自身の残りHPを最大HPの５０％にし、敵単体に最大ＨＰと戦闘中に失ったＨＰ
    の合計を参照して基礎ダメージを求める。
    隣接する敵にもダメージを与える。
    戦闘中に失ったＨｐの累計値は自身の最大ＨＰ９０％を超えない。必殺技を発動した後にリセットされる。
天賦
    ダメージを受けるまたは、ＨＰを消費したときにチャージを１獲得し、最大５層
    チャージが５層たまったときに敵全体に追加攻撃を１回行う。
    自身の最大ＨＰ25%分のＨＰを回復する。チャージをすべて消費する。

共通の関数
    自身のＨＰを指定％消費する関数
通常攻撃
    useBasicAttack関数
    ｈｐ１０％消費
    (spを１消費)
戦闘スキル
    useSkillToCharacter関数
    ｈｐ３０%消費
    与ダメージup関数
    hpclamp
必殺技

天賦
追加能力１
    必殺技でクリアされる値が半分になる
追加能力２
    healingBoost+20%
    回復した値の25%分がultの累計値に加算される
追加能力３
    天賦だけの追加攻撃+20%
    追加攻撃のep回復+ 15.0f    
*/