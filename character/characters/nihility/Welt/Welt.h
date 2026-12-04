#pragma once 

#include <vector>
#include <string>

#include "..\..\..\Character.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\nihility\Welt\WeltDamageCalc.h"

class Enemy;
class BattleContext;

//@class : Welt :
//
//@class : detail
// @@
//
//@class public
// @func : onUltWeightlessDebuff
// @func : applySkillSpdDownDebuff
// @func : applyUltImprisonedDebuff
// @func : applyUltSpdDownDebuff
// @func : applyUltActionPointDebuff
// @func : applyUltWeightlessDebuff
// @func : applyGiftWeightlessSpdDownDebuff
// @func : applyGiftWeightlessDefDownDebuff
// @func : applyGiftWeightlessAdditionalDmg_calc
// @func : applyAdditional1
// @func : applyAdditional1GainEp
// @func : applyAdditional2AdditionalDmg
// @func : applyAdditional3
// @func : applyAdditional3Effect
// @func : applyAdditional3GainEp

class Welt : public Character
{
public: 

    Welt();
    ~Welt() override;
    WeltDamageCalc mDamageCalc;
        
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
    void takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;

    void onUltWeightlessDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力デバフ時の処理
    
private:
    WeltTables mTable;

    void applySkillSpdDownDebuff(Enemy& target, BattleContext& ctx); //スキルの行動遅延
    void applyUltImprisonedDebuff(Enemy& target, BattleContext& ctx); //封印の行動不能
    void applyUltSpdDownDebuff(Enemy& target, BattleContext& ctx); //ウルトの行動遅延
    void applyUltActionPointDebuff(Enemy& target, BattleContext& ctx); //ウルトの行動ポイント減少
    void applyUltWeightlessDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力
    void applyGiftWeightlessSpdDownDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力行動遅延
    void applyGiftWeightlessDefDownDebuff(Enemy& target, BattleContext& ctx); //ウルトの無重力防御低下
    float applyGiftWeightlessAdditionalDmg_calc(Enemy& target, BattleContext& ctx, float currentDmg); //ウルトの無重力付加ダメージ

    void applyAdditional1(std::vector<Enemy*>& target, Character& character, BattleContext& ctx); //追加能力1
    void applyAdditional1GainEp(BattleContext& ctx); //追加能力1のEP獲得
    float applyAdditional2AdditionalDmg(Enemy& target, BattleContext& ctx, std::string trajectoryType, float currentDmg);//付加ダメージ
    void applyAdditional3(BattleContext& ctx); //追加能力3
    void applyAdditional3Effect(float changeEffectHitToAtk, BattleContext& ctx); //追加能力3の効果
    void applyAdditional3GainEp(Enemy& target, BattleContext& ctx); //追加能力3のEP獲得

};