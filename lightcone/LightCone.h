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
    virtual void onEquip(BattleContext& ctx) {};
    virtual void onBattleStart(BattleContext& ctx) {};
    //ターン開始時、後
    virtual void onTurnStart(BattleContext& ctx) {};
    virtual void onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //自身のターン開始時、後
    virtual void onMyTurnStart(BattleContext& ctx) {};
    virtual void onMyTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};

    //１番最初のキャラクターの処理　主に敵全体を引数に持つ
    void onFirstBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    void onFirstSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    void onFirstSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onFirstSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onFirstSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onFirstUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    void onFirstUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onFirstUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onFirstUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onFirstFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    //１番最後のキャラクターの処理　主に敵全体を引数に持ち、確認する
    void onLastBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    void onLastSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    void onLastSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onLastSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onLastSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onLastUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    void onLastUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onLastUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onLastUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select);
    void onLastFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select);
    //critが発生したとき(１回)
    void onCriticalHitLightCone(BattleContext& ctx, Enemy* enemy, bool isCrit);
    //onInspectEnemyのみ
    void onFirstInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy);
    void onLastInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy);
    //敵から攻撃を受けたときに
    void onHitLightCone(BattleContext& ctx, Enemy* enemy);
    //死亡したとき
    void onDeathLightCone(BattleContext& ctx, Enemy* enemy);

    //CからEへ持続ダメージを与えるとき
    virtual void onDoT(BattleContext& ctx, Enemy* enemy) {};
    virtual void onDoTEnd(BattleContext& ctx, Enemy* enemy) {};
    //EからCへ持続ダメージを与えるとき
    virtual void onDoTTaken(BattleContext& ctx, Enemy* enemy) {};
    virtual void onDoTTakenEnd(BattleContext& ctx, Enemy* enemy) {};

protected:
    //攻撃手段に関する関数
    //すべての攻撃に共通
    virtual void onAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    //通常攻撃時、後
    virtual void onBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    //スキル使用時、後
    virtual void onSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onSkillToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerSkillToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onSkillToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerSkillToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    //奥義使用時、後
    virtual void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onUltimateToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerUltimateToCharacter(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onUltimateToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerUltimateToCharacterEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    //追加攻撃時、後
    virtual void onFollowUpAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerFollowUpAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    //敵の中身を見て判断する関数
    virtual void onInspectEnemy(BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy) { onInspectEnemy(ctx, enemy); };
    virtual void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) { onInspectEnemyEnd(ctx, enemy); };
    

    //味方に関する関数
    //回復されたとき　したとき
    virtual void onHeal(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerHeal(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onHealEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerHealEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    //シールドを追加したとき
    virtual void onShield(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerShield(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onShieldEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    virtual void onWarmerShieldEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select) {};
    //死亡したとき
    virtual void onDeath(BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerDeath(BattleContext& ctx, Enemy* enemy) {};
    //会心が発生したとき
    virtual void onCriticalHit(BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy) {};
    virtual void onCriticalHitOnAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerCriticalHitOnAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    
    //敵に関する関数
    //敵を倒したとき
    virtual void onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    //敵から攻撃を受けたとき
    virtual void onHit(BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerHit(BattleContext& ctx, Enemy* enemy) {};
    //敵が弱点撃破されたとき
    virtual void onBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    virtual void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) {};
    
    
    //バフ・デバフ関連関数
    virtual void onDebuffApplied(BattleContext& ctx, Enemy* enemy) {};
    virtual void onDebuffRemoved(BattleContext& ctx, Enemy* enemy) {};
    //デバック表示

    virtual void DebugPrintBefore(BattleContext& ctx) {};
    virtual void DebugPrintAfter(BattleContext& ctx) {};
    void print() const;


};