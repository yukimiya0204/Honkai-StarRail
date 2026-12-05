#pragma once 

#include <vector>
#include <string>

#include "..\..\..\Character.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\nihility\Welt\WeltDamageCalc.h"

class Enemy;
class Lightcone;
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
    void useBasicAttack(Enemy& target, int select) override;
    void useSkill(Enemy& target, int select) override;
    void useSkillToCharacter(Character& target, int select) override;
    void useUltimate(Enemy& target, int select) override;
    void useUltimateToCharacter(Character& target, int select) override;
    
    //web.cppで記述
    void onBattleStart() override;
    void onAlive() override;
    void onDead() override;    
    void onTurnStart() override;
    void onMyTurnStart() override;
    void onMyTurnEnd(std::vector<Enemy*>& targets, int select) override;
    void onTurnEnd(std::vector<Enemy*>& targets, int select) override;
    //characters　cppに記述する処理  
    //whatever this character attack to enemies
	void onInspectEnemy(Enemy& target, Character& source, int select) override;
	void onOwnInspectEnemy(Enemy& target, int select) override;
	void onInspectEnemyEnd(Enemy& target, Character& source, int select) override;
	void onOwnInspectEnemyEnd(Enemy& target, int select) override;

    void onAttack(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnAttack(std::vector<Enemy*>& targets, int select) override;
    void onAttackEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnAttackEnd(std::vector<Enemy*>& targets, int select) override;
    //basic attack to enemies
    void onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnBasicAttackStart(std::vector<Enemy*>& targets, int select) override;
    void onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, int select) override;
    //skill attack to enemies  
    void onSkillStart(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnSkillStart(std::vector<Enemy*>& targets, int select) override;
    void onSkillEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnSkillEnd(std::vector<Enemy*>& targets, int select) override;
    //skill to character
    void onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnSkillToCharacterStart(std::vector<Character*>& targets, int select) override;
    void onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, int select) override;
    //ultimate attack to enemies
    void onUltimateStart(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnUltimateStart(std::vector<Enemy*>& targets, int select) override;
    void onUltimateEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnUltimateEnd(std::vector<Enemy*>& targets, int select) override;
    //ultimate to character
    void onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, int select) override;
    void onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, int select) override;
    //follow up to enemies
    void onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnFollowUpAttack(std::vector<Enemy*>& targets, int select) override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, int select) override;
    //crit hit
    void onCriticalHit(Enemy& target, Character& source) override;
    void onOwnCriticalHit(Enemy& target) override;
    //heal to character 
    void onHealStart(std::vector<Character*>& targets, Character& source, int select) override;
    void onHealEnd(std::vector<Character*>& targets, Character& source, int select) override;
    //healed by character
    void onHealedStart(Character& source, std::vector<Character*>& targets, int select) override;
    void onHealedEnd(Character& source, std::vector<Character*>& targets, int select) override;
    //stare from outsider
    void onOutSiderHealStart(Character& source, std::vector<Character*>& targets, int select) override;
    void onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, int select) override;

    void onTakeDamaged(Enemy& target, int select) override;
    //敵のtakeDamageの中に記述する処理
    void onEnemyKilled(Enemy& target, int select) override;
    void takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, Element element) override;

    void onUltWeightlessDebuff(Enemy& target); //ウルトの無重力デバフ時の処理
    
private:
    WeltTables mTable;

    void applySkillSpdDownDebuff(Enemy& target); //スキルの行動遅延
    void applyUltImprisonedDebuff(Enemy& target); //封印の行動不能
    void applyUltSpdDownDebuff(Enemy& target); //ウルトの行動遅延
    void applyUltActionPointDebuff(Enemy& target); //ウルトの行動ポイント減少
    void applyUltWeightlessDebuff(Enemy& target); //ウルトの無重力
    void applyGiftWeightlessSpdDownDebuff(Enemy& target); //ウルトの無重力行動遅延
    void applyGiftWeightlessDefDownDebuff(Enemy& target); //ウルトの無重力防御低下
    float applyGiftWeightlessAdditionalDmg_calc(Enemy& target, float currentDmg); //ウルトの無重力付加ダメージ

    void applyAdditional1(std::vector<Enemy*>& target, Character& character); //追加能力1
    void applyAdditional1GainEp(); //追加能力1のEP獲得
    float applyAdditional2AdditionalDmg(Enemy& target, std::string trajectoryType, float currentDmg);//付加ダメージ
    void applyAdditional3(); //追加能力3
    void applyAdditional3Effect(float changeEffectHitToAtk); //追加能力3の効果
    void applyAdditional3GainEp(Enemy& target); //追加能力3のEP獲得

};