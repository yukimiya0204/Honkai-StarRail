#pragma once 

#include <vector>
#include <string>

#include "..\..\..\Character.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\destruction\Clara\ClaraDamageCalc.h"

class Clara : public Character{
public: 
    
        Clara();
        ~Clara() override;
    void loadPrameters() override;
    ClaraDamageCalc mDamageCalc;
            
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
    void takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;

private:
    ClaraTables mTable;

    void applyUltDmgMigrationBuff();
    void applyUltAggroUpBuff();
    void applyGiftDmgMigrationBuff();
    void applyCounterAttackStackBuff();
    void applyCounterAttackBuff(Enemy& target);
    void applyAdditional3Buff();
    void useCounterAttack(Enemy& target, BattleContext& ctx, int select);
    void useCounterAttackByStack(Enemy& target, BattleContext& ctx, BuffEntry& buff, int select);
    
    float CounterAttackDamageMultiplier; // 反撃ダメージ倍率 この倍率は一定であり、追加能力の3である。

    float basicAttackEP;
    float BasicAttackHitCount;
    float basicAttackReduction;
    float skillEP;
    float skillHitCount;
    float skillReduction;
    int ultDmgMitigrationBuffDuration;
    float ultAggroUpBuffValue;
    int ultAggroUpBuffDuration;
    int ultCounterAttackStackBuffDuration;
    int ultCounterAttackStackBuffStack;
    float ultEP;
    float giftDmgMitigrationBuffValue;
    float followUpEP;
    float enhancedFollowUpEP;
    float followUpReduction;
    float enhancedFollowUpReduction;
    float additional1BaseRate;
    float additional2Res;
    float additional3BuffValue;

};