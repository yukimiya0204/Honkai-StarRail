#pragma once 

#include <vector>
#include <string>

#include "..\..\..\Character.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\hunt\Yanqing\YanqingDamageCalc.h"

class Enemy;
class BattleContext;

//@class : Yanqing :
//
//@class : detail
// @@
//
//@class public
// @func : applyGiftBuffBySkill
// @func : applyUltCritRateBuff
// @func : applyUltCritDmgBuff
// @func : applyGiftCritRateBuff
// @func : applyGiftCritDmgBuff
// @func : applyGift
// @func : applyGiftFollowUpAttack
// @func : applyGiftFrozenDebuff
// @func : resetBuffOnHit
// @func : applyAdditional1
// @func : applyAdditional2
// @func : applyAdditional3

class Yanqing : public Character
{
public: 

    Yanqing();
    ~Yanqing() override;
    YanqingDamageCalc mDamageCalc;
        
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
	void onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select) override;
	void onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select) override;
	void onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select) override;
	void onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select) override;

    void onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //basic attack to enemies
    void onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //skill attack to enemies  
    void onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //skill to character
    void onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //ultimate attack to enemies
    void onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //ultimate to character
    void onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //follow up to enemies
    void onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //crit hit
    void onCriticalHit(Enemy& target, Character& source, BattleContext& ctx) override;
    void onOwnCriticalHit(Enemy& target, BattleContext& ctx) override;
    //heal to character 
    void onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    //healed by character
    void onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //stare from outsider
    void onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;

    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select) override;
    //敵のtakeDamageの中に記述する処理
    void onEnemyKilled(Enemy& target, BattleContext& ctx, int select) override;



private:
public:
private:
    YanqingTables mTable;

    void applyGiftBuffBySkill();
    void applyUltCritRateBuff();
    void applyUltCritDmgBuff();
    void applyGiftCritRateBuff();
    void applyGiftCritDmgBuff();
    float applyGift(float currentDmg, Enemy& target, BattleContext& ctx);
    float applyGiftFollowUpAttack(float currentDmg,Enemy& target, BattleContext& ctx);
    void applyGiftFrozenDebuff(Enemy& target, BattleContext& ctx);
    void resetBuffOnHit();

    void applyAdditional1(Enemy& target, BattleContext& ctx);
    void applyAdditional2();
    void applyAdditional3();


    float ultCritRate = 0.60f;
    float giftBaseRate = 0.65f;
    float additional1Rate = 0.30f;

};

//メモ
/*
天賦の追加攻撃の判定が味方全員か本人だけか
天賦の能力がすべてスキルのバフ依存なるか確認する
*/