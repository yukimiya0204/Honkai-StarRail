#pragma once

#include <string>
#include <vector>


#include "../lightcone/LightCone.h"
#include "../common/Math.h"

class BattleContext;
class Enemy;

class Character{
public:
    Unit_ID id;
    std::string name;
    Element     element;
    Path        path;
    bool        isSamePath;
    bool        isCharacter;
    bool        isTurnSkip;
    bool        isCritOnAttack;
    Status      status;
    Math        math;

    LightCone* lightCone;
    std::vector<BuffEntry> buffs;
    std::vector<Enemy*> targetEnemies;
    //コンストラクタ・デストラクタ
    Character();
    virtual ~Character();
    //ダメージ・回復
    void heal(int amount);
    void gainEP(float amount);
    bool canUseUltimate()   const;
    void consumeEP();
    bool oneMore;
    bool isAdditionalTurn;
    int  remainingExtraTurn;  //追加ターンのストック数

    void takeDebuff(int dmg, Element element);
    void checkTargetableForEnemies(std::vector<Enemy*>& enemies, BattleContext& ctx);
    
    //生死判定
    bool isAlive();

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
    void removeBuffByEnemySourceId(Unit_ID id, Unit_ID enemy_id);
    //バフ・デバフの中身書き換え
    void extendBuffDuration(BuffId buffid, int duration);
    //アグロ値の取得
    float getBaseAggro(Path path) const;
    //デバック
    void printStatus();
    void printfBuffs();
    //光円錐装備 
    void equipLightCone(LightCone* lc);
    //各キャラの動きをすべてのキャラクターに適応できるようにまとめた
    float applyAdditionalByAttack(Enemy& target, BattleContext& ctx, float currentDmg);//攻撃中の付加ダメージ適応
    void applyBuffsByAttackForThis(std::vector<Enemy*>& target, Character& character, BattleContext& ctx);//すべての攻撃が終了した後のバフ適用
    void applyBuffsByDamageTaken(Character& target, BattleContext& ctx);
    void applyBuffsByDeath(Character& target, BattleContext& ctx);
  
    //純粋仮想関数1
    virtual void useBasicAttack(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void useSkill(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void useSkillToCharacter(Character& target, BattleContext& ctx, int select) = 0;
    virtual void useUltimate(Enemy& target, BattleContext& ctx, int select) = 0;
    virtual void useUltimateToCharacter(Character& target, BattleContext& ctx, int select) = 0;
    virtual void onBattleStart(BattleContext& ctx) = 0;
    virtual void onAlive(BattleContext& ctx) = 0;
    virtual void onDead(BattleContext& ctx) = 0;    
    virtual void onTurnStart(BattleContext& ctx) = 0;
    virtual void onMyTurnStart(BattleContext& ctx) = 0;
    virtual void onMyTurnEnd(BattleContext& ctx) = 0;
    virtual void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) = 0;
    virtual void onTakeDamaged(Enemy& target, BattleContext& ctx, int select) = 0;

    virtual void takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element) ;

};