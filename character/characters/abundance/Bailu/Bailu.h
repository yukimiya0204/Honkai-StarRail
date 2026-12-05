#pragma once 

#include <vector>

#include "..\..\..\Character.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\abundance\Bailu\BailuDamageCalc.h"

class Enemy;
class Lightcone;
class BattleContext;

//@class : Bailu : 白露の設計図
//
//@class : detail : 
// @@ 通常攻撃 : 雷属性ダメージを与える。
// @@ 戦闘スキル : 自身を含むランダムな味方を３回だけ回復する。
// @@ 必殺技 : 味方全体を回復する。
// @@ 天賦 : 死んだ味方を１回だけ復活させる
//@class public
// @func : onUltHeal : 
// @func : applyGiftForDeath : 死んだ味方に対して復活
// @func : canGift : 天賦を発動できるか
// @func : healAmountByUltBuff : 必殺技によるバフ
//@class private 
// @func : applyUltBuff : 必殺技によるバフ
// @func : getUltBuffAbleCount : 必殺技によるバフ適応可能回数
// @func : applyAdditional1 : 回復したとき、最大HPを超えたら、最大HP上昇バフ適応
// @func : applyAdditional3 : 

class Bailu : public Character
{
public: 

    Bailu();
    ~Bailu() override;
    BailuDamageCalc mDamageCalc;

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
    
    void onUltHeal(Character& target, BuffEntry& buff);
    void applyGiftForDeath(Character& target);
    float healAmountByUltBuff(float maxHp) const;
    inline bool canGift() const { return canGiftForDeath; }

private:

    BailuTables mTable;
    
    void applyUltBuff(Character& target);
    int  getUltBuffAbleCount();

    void applyAdditional1(Character& target);
    void applyAdditional3(Character& target);

    bool canGiftForDeath;
};