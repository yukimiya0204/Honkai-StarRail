#pragma once

#include <string>
#include <vector>


#include "..\lightcone\Lightcone.h"
#include "..\relic\RelicSet.h"
#include "..\common\Math.h"
#include "..\common\Base.h"

class Enemy;
class BattleContext;

// @class Character : キャラクター必要最低限処理
//@class : Character :
//
//@class : detail
// @@
//
//@class public
// @func : gainEP
// @func : canUseUltimate
// @func : consumeEP
// @func : takeDebuff
// @func : checkTargetableForEnemies
// @func : isCritical
// @func : reductionToughness
// @func : onTurnStartToCheckBuffs
// @func : tickDebuffs
// @func : tickSkillDebuffs
// @func : applyBleedDebuff
// @func : applyBurnDebuff
// @func : applyFrozenDebuff
// @func : applyShockDebuff
// @func : applyWindShearDebuff
// @func : applyEntanglementDebuff
// @func : applyEntanglementActionPointDebuff
// @func : applyImprisonmentDebuff
// @func : applyImprisonmentActionPointDebuff
// @func : getBaseAggro
// @func : printStatus
// @func : printfBuffs
// @func : equiplightcone
// @func : resetEnemyFirstToughness
// @func : applyBuffsByDamageTaken
// @func : applyBuffsByDeath
// @func : useBasicAttack
// @func : useSkill
// @func : useSkillToCharacter
// @func : useUltimate
// @func : useUltimateToCharacter
// @func : onBattleStart
// @func : onAlive
// @func : onDead
// @func : onTurnStart
// @func : onMyTurnStart
// @func : onMyTurnEnd
// @func : onTurnEnd
// @func : onInspectEnemy
// @func : onOwnInspectEnemy
// @func : onInspectEnemyEnd
// @func : onOwnInspectEnemyEnd
// @func : onAttack
// @func : onOwnAttack
// @func : onAttackEnd
// @func : onOwnAttackEnd
// @func : onBasicAttackStart
// @func : onOwnBasicAttackStart
// @func : onBasicAttackEnd
// @func : onOwnBasicAttackEnd
// @func : onSkillStart
// @func : onOwnSkillStart
// @func : onSkillEnd
// @func : onOwnSkillEnd
// @func : onSkillToCharacterStart
// @func : onOwnSkillToCharacterStart
// @func : onSkillToCharacterEnd
// @func : onOwnSkillToCharacterEnd
// @func : onUltimateStart
// @func : onOwnUltimateStart
// @func : onUltimateEnd
// @func : onOwnUltimateEnd
// @func : onUltimateToCharacterStart
// @func : onOwnUltimateToCharacterStart
// @func : onUltimateToCharacterEnd
// @func : onOwnUltimateToCharacterEnd
// @func : onFollowUpAttack
// @func : onOwnFollowUpAttack
// @func : onFollowUpAttackEnd
// @func : onOwnFollowUpAttackEnd
// @func : onCriticalHit
// @func : onOwnCriticalHit
// @func : onHealStart
// @func : onHealEnd
// @func : onHealedStart
// @func : onHealedEnd
// @func : onOutSiderHealStart
// @func : onOutSiderHealEnd
// @func : onTakeDamaged
// @func : onEnemyKilled
// @func : takeDamage
// @func : onFirstInspectEnemyCharacter
// @func : onFirstBasicCharacter
// @func : onFirstSkillCharacter
// @func : onFirstSkillBuffCharacter
// @func : onFirstSkillShieldCharacter
// @func : onFirstSkillHealCharacter
// @func : onFirstUltimateCharacter
// @func : onFirstUltimateBuffCharacter
// @func : onFirstUltimateShieldCharacter
// @func : onFirstUltimateHealCharacter
// @func : onFirstFollowUpAttackCharacter
// @func : onLastInspectEnemyCharacter
// @func : onLastBasicCharacter
// @func : onLastSkillCharacter
// @func : onLastSkillBuffCharacter
// @func : onLastSkillShieldCharacter
// @func : onLastSkillHealCharacter
// @func : onLastUltimateCharacter
// @func : onLastUltimateBuffCharacter
// @func : onLastUltimateShieldCharacter
// @func : onLastUltimateHealCharacter
// @func : onLastFollowUpAttackCharacter

class Character : public Base{
public:
    CharacterID id;
    Element     element;
    Path        path;
    bool        isSamePath;
    bool        isCharacter;
    bool        isTurnSkip;
    bool        isCritOnAttack;
    Math        math;
    

    Lightcone* lightcone;
    std::vector<Enemy*> targetEnemies;

    //コンストラクタ・デストラクタ
    Character();
    virtual ~Character();
    //ダメージ・回復
    void gainEP(float amount);
    bool canUseUltimate()   const;
    void consumeEP();
    bool notUseTurn;
    bool oneMore;
    bool isAdditionalTurn;
    int  remainingExtraTurn;  //追加ターンのストック数

    void takeDebuff(int dmg, CharacterID id, Unit_ID enemy_id, Element element, BattleContext& ctx);
    void checkTargetableForEnemies(std::vector<Enemy*>& enemies, BattleContext& ctx);
    
    //会心判定
    bool isCritical();

    //靭性
    //靭性削り(判定込み)
    void reductionToughness(Enemy& enemy, float amount, Element element, BattleContext& ctx);
    //バフ管理
    void onTurnStartToCheckBuffs(BattleContext& ctx);
    //デバフ管理
    void tickDebuffs(BattleContext& ctx) ;   // DoT処理
    void tickSkillDebuffs(BattleContext& ctx, const BuffEntry& buff) ;
    void applyBleedDebuff(BattleContext& ctx, Enemy& enemy);
    void applyBurnDebuff(BattleContext& ctx, Enemy& enemy);
    void applyFrozenDebuff(BattleContext& ctx, Enemy& enemy);
    void applyShockDebuff(BattleContext& ctx, Enemy& enemy);
    void applyWindShearDebuff(BattleContext& ctx, Enemy& enemy);
    void applyEntanglementDebuff(BattleContext& ctx, Enemy& enemy);
    void applyEntanglementActionPointDebuff(BattleContext& ctx, Enemy& enemy);
    void applyImprisonmentDebuff(BattleContext& ctx, Enemy& enemy);
    void applyImprisonmentActionPointDebuff(BattleContext& ctx, Enemy& enemy);

    //アグロ値の取得
    float getBaseAggro(Path path) const;
    //デバック
    void printStatus();
    void printfBuffs();
    //光円錐装備 
    void equiplightcone(Lightcone* lc, BattleContext& ctx);
    //敵の靭性をfirsttoughnessフラグをリセット
    void resetEnemyFirstToughness(BattleContext& ctx);
    //各キャラの動きをすべてのキャラクターに適応できるようにまとめた
    void applyBuffsByDamageTaken(Character& target, BattleContext& ctx);
    void applyBuffsByDeath(Character& target, BattleContext& ctx);
  
    //純粋仮想関数
    virtual void useBasicAttack(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void useSkill(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void useSkillToCharacter(Character& target, BattleContext& ctx, int select) = 0;
    virtual void useUltimate(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void useUltimateToCharacter(Character& target, BattleContext& ctx, int select) = 0;
    
    //web.cppで記述
    virtual void onBattleStart(BattleContext& ctx) = 0;
    virtual void onAlive(BattleContext& ctx) = 0;
    virtual void onDead(BattleContext& ctx) = 0;    
    virtual void onTurnStart(BattleContext& ctx) = 0;
    virtual void onMyTurnStart(BattleContext& ctx) = 0;
    virtual void onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //Enemy 1体に対する処理
    //敵の中身を見て判断する
    virtual void onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select) = 0;
    //characters　cppに記述する処理  
    //whatever this character attack to enemies
    virtual void onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //basic attack to enemies
    virtual void onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //skill attack to enemies  
    virtual void onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //skill to character
    virtual void onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    //ultimate attack to enemies
    virtual void onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //ultimate to character
    virtual void onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    //follow up to enemies
    virtual void onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //crit hit
    virtual void onCriticalHit(Enemy& target, Character& source, BattleContext& ctx) = 0;
    virtual void onOwnCriticalHit(Enemy& target, BattleContext& ctx) = 0;
    //heal to character 
    virtual void onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    virtual void onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) = 0;
    //healed by character
    virtual void onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    //stare from outsider
    virtual void onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;

    virtual void onTakeDamaged(Enemy& target, BattleContext& ctx, int select) = 0;
    //敵のtakeDamageの中に記述する処理
    virtual void onEnemyKilled(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element);

    //上記の仮想関数をまとめる
    //１番最初のキャラクターの処理　主に敵全体を引数に持つ
    void onFirstInspectEnemyCharacter(Enemy& target, BattleContext& ctx, int select);
    void onFirstBasicCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);
    void onFirstSkillCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);
    void onFirstSkillBuffCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onFirstSkillShieldCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onFirstSkillHealCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onFirstUltimateCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);
    void onFirstUltimateBuffCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onFirstUltimateShieldCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onFirstUltimateHealCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onFirstFollowUpAttackCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);
    //１番最後のキャラクターの処理　主に敵全体を引数に持ち、確認する
    void onLastInspectEnemyCharacter(Enemy& target, BattleContext& ctx, int select);
    void onLastBasicCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);
    void onLastSkillCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);
    void onLastSkillBuffCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onLastSkillShieldCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onLastSkillHealCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onLastUltimateCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);
    void onLastUltimateBuffCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onLastUltimateShieldCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onLastUltimateHealCharacter(std::vector<Character*>& targets, BattleContext& ctx, int select);
    void onLastFollowUpAttackCharacter(std::vector<Enemy*>& targets, BattleContext& ctx, int select);

};

//キャラクターの行動に関する処理をまとめる
/*
共通の攻撃
通常
本人が通常攻撃
スキル
本人がスキルを使用
必殺技
本人が必殺技を使用
追加攻撃
本人が追加攻撃
onCriticalHit
本人がクリティカルヒット
第１者として味方を回復するときの処理
第２者として味方を回復されるときの処理
(第三者として味方がだれかに回復を行うとき)回復するときの処理

*/
