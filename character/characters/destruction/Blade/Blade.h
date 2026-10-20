#pragma once


#include <vector>
#include <string>
#include "..\..\..\Character.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\destruction\Blade\BladeDamageCalc.h"


class Blade : public Character{
public:
    Blade();
    ~Blade() override;
    void loadPrameters() override;

    BladeDamageCalc mDamageCalc;

    //純粋仮想関数
    void useBasicAttack(Enemy& target, BattleContext& ctx, int select) override;
    void useSkill(Enemy& target, BattleContext& ctx, int select) override;
    void useSkillToCharacter(Character& target, BattleContext& ctx, int select) override;
    void useUltimate(Enemy& target, BattleContext& ctx, int select) override;
    void useUltimateToCharacter(Character& target, BattleContext& ctx, int select) override;
    
    //web.cppで記述
    void onBattleStart(BattleContext& ctx) override;
    void onAlive(BattleContext& ctx) override;
    void onDead(BattleContext& ctx) override;    
    void onTurnStart(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
    void onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //characters　cppに記述する処理  
    //whatever this character attack to enemies
	void onInspectEnemy(Enemy& target, BattleContext& ctx, int select) override;
	void onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select) override;
	void onInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select) override;
	void onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select) override;

    void onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //basic attack to enemies
    void onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //skill attack to enemies  
    void onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //skill to character
    void onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //ultimate attack to enemies
    void onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //ultimate to character
    void onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //follow up to enemies
    void onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //crit hit
    void onCriticalHit(Enemy& target, BattleContext& ctx) override;
    void onOwnCriticalHit(Enemy& target, BattleContext& ctx) override;
    //heal to character 
    void onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //healed by character
    void onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //stare from outsider
    void onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;

    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select) override;
    //敵のtakeDamageの中に記述する処理
    void onEnemyKilled(Enemy& target, BattleContext& ctx, int select) override;

    //characters.cppで記述
    void takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;

    void onHellscapeBasicAttack(Enemy& target, BattleContext& ctx, int select)                          ;
    bool getIsHellscape() const { return isHellscape; }

    float ultHpAmount;
private:
    BladeTables mTable;
    float getUltHpClearRate();

    void applyHpConsume(float rate);
    void applyHpPlus(float amount);
    void useNormalBasicAttack(Enemy& enemy, BattleContext& ctx, int select);
    void useEnhancedBasicAttack(Enemy& enmey, BattleContext& ctx, int select);
    void useFollowUpAttack(BattleContext& ctx);

    void applySkillDmgBoostBuff();
    void applyUltHpClear();
    void applyUltHalfHp();

    void applyAdditional2();
    void applyEpAdditional3();

    int giftStack = 0;
    bool canStack = false;
    bool isHellscape = false; //地獄変状態かどうか

    float additional2CurrentHp = 0.0f;

    float basicAttackEP;
    float enhancedBasicAttackEP;
    int basicAttackHitCount;
    int enhancedBasicHitCount;
    float basicAttackReduction;
    float enhancedBasicAttackReduction_Main;
    float enhancedBasicAttackReduction_Adjacent;
    float basicHpConsumeRate;
    int skillDmgBoostBuffDuration;
    float skillEP;
    int skillHitCount;
    float skillHpConsumeRate;
    float ultEP;
    float ultReduction;
    int giftMaxStack;
    int giftResetStack;
    float followUpEP;
    int followUpHitCount;
    float followUpReduction;
    float ultHpMaxRate;
    float ultHpConsumeRate;
    float ultHpClearRate;
    float followUpHpHealRate;
    float additional2HpBoost;
    float additional2HealedHp;
    float additional3FollowUpBoost;
    float additional3Ep;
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