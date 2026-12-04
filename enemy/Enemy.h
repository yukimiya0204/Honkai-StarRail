#pragma once

#include <string>
#include <vector>


#include "..\common\Math.h"
#include "..\common\Base.h"


class BattleContext;
class Character;

// @class Enemy : 敵の必要最低限処理
//@class : Enemy :
//
//@class : detail
// @@
//
//@class public
// @func : isToughnessBreak
// @func : isFirstToughnessBreak
// @func : reduceToughness
// @func : resetToughness
// @func : resetFirstToughness
// @func : takeDamage
// @func : onTakeDamage
// @func : onTakeDamageAsToCharactersBuff
// @func : onTakeDamageAsToDebuff
// @func : takeDebuff
// @func : act
// @func : onTurnStartToResetStack
// @func : onTurnStartToCheckBuffs
// @func : onAttack
// @func : followUp
// @func : IfKilledEnemy
// @func : checkTargetable
// @func : isTargetable
// @func : tickDebuffs
// @func : tickDoTDebuffs
// @func : tickImmobileDebuffs
// @func : tickSkillDebuffs
// @func : DoTDmg
// @func : SkillDoTDmg
// @func : BleedDmg
// @func : BurnDmg
// @func : FrozenDmg
// @func : ShockDmg
// @func : WindShearDmg
// @func : EntanglementDmg
// @func : applyBleedDebuff
// @func : applyBurnDebuff
// @func : applyFrozenDebuff
// @func : applyShockDebuff
// @func : applyWindShearDebuff
// @func : applyEntanglementDebuff
// @func : applyEntanglementActionPointDebuff
// @func : applyImprisonmentDebuff
// @func : applyImprisonmentActionPointDebuff
// @func : printStatus

class Enemy : public Base{
public:
    Enemy();
    virtual ~Enemy();
    CharacterID id;
    Unit_ID enemy_id;
    std::string name;
    bool        isTurnSkip;
    bool        isNormalEnemy;
    bool        isEliteEnemy;
    Math      math;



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
