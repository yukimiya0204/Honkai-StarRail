#pragma once

#include <string>
#include <vector>

#include "..\common\type\Types.h"
#include "..\common\type\Element.h"
#include "..\character\Status.h"
#include "..\common\Math.h"

class Character;
class Enemy;
class BattleContext;

class LightCone{
public:
    LightCone();
    virtual ~LightCone();

    Unit_ID         id;
    std::string     name;
    std::string     classkey;
    int             level;
    int             rank;
    Path            path;
    Math            math;

    Status          baseStatus;
    //戦闘開始時
    virtual void onEquip(BattleContext& ctx, CharacterID characterId) {};
    virtual void onBattleStart(BattleContext& ctx, CharacterID characterId) {};
    //ターン開始時、後
    virtual void onTurnStart(BattleContext& ctx, CharacterID characterId) {};
    virtual void onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, CharacterID characterId) {};
    //自身のターン開始時、後
    virtual void onMyTurnStart(BattleContext& ctx, CharacterID characterId) {};
    virtual void onMyTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, CharacterID characterId) {};

    //１番最初のキャラクターの処理　主に敵全体を引数に持つ
    void onFirstBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    //１番最後のキャラクターの処理　主に敵全体を引数に持ち、確認する
    void onLastBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    //critが発生したとき(１回)
    void onCriticalHitLightCone(BattleContext& ctx, Enemy* enemy, bool isCrit, CharacterID characterId);
    //onInspectEnemyのみ
    void onFirstInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);
    void onLastInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);
    //敵から攻撃を受けたときに
    void onHitLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);
    //死亡したとき
    void onDeathLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);

    //CからEへ持続ダメージを与えるとき
    virtual void onDoT(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onDoTEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    //EからCへ持続ダメージを与えるとき
    virtual void onDoTTaken(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onDoTTakenEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};

protected:
    //攻撃手段に関する関数
    //すべての攻撃に共通
    virtual void onAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //通常攻撃時、後
    virtual void onBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //スキル使用時、後
    virtual void onSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onSkillToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerSkillToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onSkillToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerSkillToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //奥義使用時、後
    virtual void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onUltimateToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerUltimateToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onUltimateToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerUltimateToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //追加攻撃時、後
    virtual void onFollowUpAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerFollowUpAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //敵の中身を見て判断する関数
    virtual void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) { onInspectEnemy(ctx, enemy, characterId); };
    virtual void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) { onInspectEnemyEnd(ctx, enemy, characterId); };
    

    //味方に関する関数
    //回復されたとき　したとき
    virtual void onHeal(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerHeal(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onHealEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerHealEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //シールドを追加したとき
    virtual void onShield(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerShield(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onShieldEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerShieldEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //死亡したとき
    virtual void onDeath(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerDeath(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    //会心が発生したとき
    virtual void onCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onCriticalHitOnAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerCriticalHitOnAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    
    //敵に関する関数
    //敵を倒したとき
    virtual void onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //敵から攻撃を受けたとき
    virtual void onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    //敵が弱点撃破されたとき
    virtual void onBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    
    
    //バフ・デバフ関連関数
    virtual void onDebuffApplied(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    virtual void onDebuffRemoved(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {};
    //デバック表示

    virtual void DebugPrintBefore(BattleContext& ctx, CharacterID characterId) {};
    virtual void DebugPrintAfter(BattleContext& ctx, CharacterID characterId) {};
    void print() const;


};