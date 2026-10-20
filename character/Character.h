#pragma once

#include <string>
#include <vector>


#include "..\lightcone\Lightcone.h"
#include "..\common\Math.h"

class BattleContext;
class Enemy;

class Character{
public:
    CharacterID id;
    Element     element;
    Path        path;
    bool        isSamePath;
    bool        isCharacter;
    bool        isTurnSkip;
    bool        isCritOnAttack;
    Status      status;
    Math        math;
    

    Lightcone* lightcone;
    std::vector<BuffEntry> buffs;
    std::vector<Enemy*> targetEnemies;

    //コンストラクタ・デストラクタ
    Character();
    virtual ~Character();
    //テーブルロード
    virtual void loadPrameters() = 0;
    //ダメージ・回復
    void heal(int amount);
    void gainEP(float amount);
    bool canUseUltimate()   const;
    void consumeEP();
    bool notUseTurn;
    bool oneMore;
    bool isAdditionalTurn;
    int  remainingExtraTurn;  //追加ターンのストック数

    void takeDebuff(int dmg, Element element);
    void checkTargetableForEnemies(std::vector<Enemy*>& enemies, BattleContext& ctx);
    
    //生死判定
    bool isAlive();

    //会心判定
    bool isCritical();

    //靭性
    //靭性削り(判定込み)
    void reductionToughness(Enemy& enemy, float amount, Element element, BattleContext& ctx);

    //バフ後のステータス再計算
    void Status_Atk_calc(bool isGame); // ステータス管理：攻撃力（バフ）計算
    void Status_Def_calc(bool isGame); // ステータス管理：防御力（バフ）計算
    void Status_Hp_calc(bool isGame);  // ステータス管理：HP（バフ/増加）計算
    void Status_Spd_calc(bool isGame); // ステータス管理：速度（バフ）計算
    //バフ管理
    void addBuff(BuffEntry buff);
    void tickBuffs(BattleContext& ctx);          //ターン開始バフ
    void tickBuffsOwnTurn();   //ターン終了バフ
    void onTurnStartToCheckBuffs(BattleContext& ctx);
    void applyBuffEffect(const BuffEntry& buff);
    void removeBuffEffect(const BuffEntry& buff);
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
    int countDebuffs(BattleContext& ctx) const;

    bool isFrozen()      const;
    bool isImprisoned()  const;
    //バフ・デバフの有効判定
    bool isBuffActive(BuffId buffid) const;
    bool hasBuffStack(BuffId buffid) const;
    bool searchBuffToCharacter(BuffId buffid, const Character& character) const;
    BuffEntry& getBuff(BuffId buffid);
    BuffEntry* searchBuff(BuffId buffid, Enemy* target);
    void removeBuffByBuffId(BuffId buffid);
    void removeBuffByEnemySourceId(CharacterID id, Unit_ID enemy_id);
    //バフ・デバフの中身書き換え
    void extendBuffDuration(BuffId buffid, int duration);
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
    float applyAdditionalByAttack(Enemy& target, BattleContext& ctx, float currentDmg);//攻撃中の付加ダメージ適応
    void applyBuffsByAttackForThis(std::vector<Enemy*>& target, Character& character, BattleContext& ctx);//すべての攻撃が終了した後のバフ適用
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
    virtual void onInspectEnemy(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void onInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select) = 0;
    //characters　cppに記述する処理  
    //whatever this character attack to enemies
    virtual void onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //basic attack to enemies
    virtual void onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //skill attack to enemies  
    virtual void onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //skill to character
    virtual void onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    //ultimate attack to enemies
    virtual void onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //ultimate to character
    virtual void onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    //follow up to enemies
    virtual void onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    //crit hit
    virtual void onCriticalHit(Enemy& target, BattleContext& ctx) = 0;
    virtual void onOwnCriticalHit(Enemy& target, BattleContext& ctx) = 0;
    //heal to character 
    virtual void onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) = 0;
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
