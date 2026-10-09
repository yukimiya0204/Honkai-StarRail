#pragma once

#include <string>
#include <vector>


#include "..\common\Element.h"
#include "..\battle\damage\damageCalcs\DotCalc\DoTCalc.h"
#include "..\common\Math.h"


class BattleContext;
class Character;


class Enemy{
public:
    Enemy();
    virtual ~Enemy();
    CharacterID id;
    Unit_ID enemy_id;
    std::string name;
    bool        isTurnSkip;
    bool        isNormalEnemy;
    bool        isEliteEnemy;
    Status      status;
    Math      math;
    DoTCalc dotCalc;

    std::vector<BuffEntry> buffs;

    //==== 弱点 ====
    std::vector<Element> weakList;
    int         weakCount;

    //======靭性======
    bool        isToughnessBreak() const;
    bool        isFirstToughnessBreak() const;
    void        reduceToughness(BattleContext& ctx, float amount, Element attackElem, CharacterID id);
    void        resetToughness();
    void        resetFirstToughness();

    //=======ダメージ・回復=======
    virtual void    takeDamage(int dmg, Character* source,
                     std::string type, BattleContext& ctx);
    void onTakeDamage(Character& source, BattleContext& ctx);//各キャラクターから与えられたデバフIdに応じた処理を行う
    void onTakeDamageAsToCharactersBuff(Character& source, BattleContext& ctx);
    void onTakeDamageAsToDebuff(Character& source, BattleContext& ctx);
    void        takeDebuff(int dmg, Element element);
    bool        isAlive()  const;

    //===========ステータス取得============
    const Status& getStatus() const;
    void Status_Atk_calc(bool isGame); // ステータス管理：攻撃力（バフ）計算
    void Status_Def_calc(bool isGame); // ステータス管理：防御力（バフ）計算
    void Status_Hp_calc(bool isGame);  // ステータス管理：HP（バフ/増加）計算
    void Status_Spd_calc(bool isGame); // ステータス管理：速度（バフ）計算

    //==============行動==============
    virtual void act(BattleContext& ctx) {};
    void onTurnStartToResetStack(BattleContext& ctx);// ターン開始時にスタックをリセットする処理
    void onTurnStartToCheckBuffs(BattleContext& ctx); // ターン開始時にバフをチェックする処理
    void onAttack(Character& target, BattleContext& ctx, int select);
    virtual void followUp(Character& target, BattleContext& ctx, int select) {};
    virtual void IfKilledEnemy(BattleContext& ctx) {};
    virtual void checkTargetable(BattleContext& ctx) {};
    bool isTargetable() const {return canBeTakenDamage;} // ターゲット可能かどうかを返す
    //=============バフ・デバフ処理==========
    void addBuff(BuffEntry buff);
    void tickBuffs(BattleContext& ctx);
    void tickBuffsOwnTurn();
    void applyBuffEffect(const BuffEntry& buff);
    void removeBuffEffect(const BuffEntry& buff);
    void removeBuffByBuffId(BuffId buffid);
    void tickDebuffs(BattleContext& ctx);
    void tickDoTDebuffs(BattleContext& ctx, BuffEntry& buff);
    void tickImmobileDebuffs(BattleContext& ctx, BuffEntry& buff);
    void tickSkillDebuffs(BattleContext& ctx, BuffEntry& buff);
    float DoTDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    float SkillDoTDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    float BleedDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    float BurnDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    float FrozenDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    float ShockDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    float WindShearDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    float EntanglementDmg(BattleContext& ctx, BuffEntry& buff, Character* character);
    void applyBleedDebuff(BattleContext& ctx, Character& source);
    void applyBurnDebuff(BattleContext& ctx, Character& source);
    void applyFrozenDebuff(BattleContext& ctx, Character& source);
    void applyShockDebuff(BattleContext& ctx, Character& source);
    void applyWindShearDebuff(BattleContext& ctx, Character& source);
    void applyEntanglementDebuff(BattleContext& ctx, Character& source);
    void applyEntanglementActionPointDebuff(BattleContext& ctx, Character& source);
    void applyImprisonmentDebuff(BattleContext& ctx, Character& source);
    void applyImprisonmentActionPointDebuff(BattleContext& ctx, Character& source);
    int countDebuffs(BattleContext& ctx) const;
    bool isFrozen() const;
    bool isImprisoned() const;
    //====バフ・デバフの有効判定====
    bool isBuffActive(BuffId buffid) const;
    bool isDebuffActive(BuffType debuff) const;
    bool hasBuffStack(BuffId buffid) const;
    bool searchBuffToCharacter(BuffId buffid, const Enemy& enemy) const;
    BuffEntry& getBuff(BuffId buffid);
    BuffEntry* searchBuff(BuffId buffid, Enemy* target);
    //=============デバック==================
    void        printStatus() const;

protected:
        //靭性破壊フラグ
    bool        toughnessBreak;
    bool        firstToughnessBreak;
    bool        canBeTakenDamage;
    int         countId;

};
