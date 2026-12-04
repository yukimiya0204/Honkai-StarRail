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

// @class Lightcone : 光円錐の必要最低限処理
//@class : Lightcone :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : onBattleStart
// @func : onTurnStart
// @func : onTurnEnd
// @func : onMyTurnStart
// @func : onMyTurnEnd
// @func : onFirstBasiclightcone
// @func : onFirstSkilllightcone
// @func : onFirstSkillBufflightcone
// @func : onFirstSkillShieldlightcone
// @func : onFirstSkillHeallightcone
// @func : onFirstUltimatelightcone
// @func : onFirstUltimateBufflightcone
// @func : onFirstUltimateShieldlightcone
// @func : onFirstUltimateHeallightcone
// @func : onFirstFollowUpAttacklightcone
// @func : onLastBasiclightcone
// @func : onLastSkilllightcone
// @func : onLastSkillBufflightcone
// @func : onLastSkillShieldlightcone
// @func : onLastSkillHeallightcone
// @func : onLastUltimatelightcone
// @func : onLastUltimateBufflightcone
// @func : onLastUltimateShieldlightcone
// @func : onLastUltimateHeallightcone
// @func : onLastFollowUpAttacklightcone
// @func : onCriticalHitlightcone
// @func : onFirstInspectEnemylightcone
// @func : onLastInspectEnemylightcone
// @func : onHitlightcone
// @func : onDeathlightcone
// @func : onDoT
// @func : onDoTEnd
// @func : onDoTTaken
// @func : onDoTTakenEnd
// @func : onAttack
// @func : onWarmerAttack
// @func : onAttackEnd
// @func : onWarmerAttackEnd
// @func : onBasicAttack
// @func : onWarmerBasicAttack
// @func : onBasicAttackEnd
// @func : onWarmerBasicAttackEnd
// @func : onSkill
// @func : onWarmerSkill
// @func : onSkillEnd
// @func : onWarmerSkillEnd
// @func : onSkillToCharacter
// @func : onWarmerSkillToCharacter
// @func : onSkillToCharacterEnd
// @func : onWarmerSkillToCharacterEnd
// @func : onUltimate
// @func : onWarmerUltimate
// @func : onUltimateEnd
// @func : onWarmerUltimateEnd
// @func : onUltimateToCharacter
// @func : onWarmerUltimateToCharacter
// @func : onUltimateToCharacterEnd
// @func : onWarmerUltimateToCharacterEnd
// @func : onFollowUpAttack
// @func : onWarmerFollowUpAttack
// @func : onFollowUpAttackEnd
// @func : onWarmerFollowUpAttackEnd
// @func : onInspectEnemy
// @func : onWarmerInspectEnemy
// @func : onInspectEnemyEnd
// @func : onWarmerInspectEnemyEnd
// @func : onHeal
// @func : onWarmerHeal
// @func : onHealEnd
// @func : onWarmerHealEnd
// @func : onShield
// @func : onWarmerShield
// @func : onShieldEnd
// @func : onWarmerShieldEnd
// @func : onDeath
// @func : onWarmerDeath
// @func : onCriticalHit
// @func : onWarmerCriticalHit
// @func : onCriticalHitOnAttack
// @func : onWarmerCriticalHitOnAttack
// @func : onKill
// @func : onWarmerKill
// @func : onHit
// @func : onWarmerHit
// @func : onBreakEff
// @func : onWarmerBreakEff
// @func : onDebuffApplied
// @func : onDebuffRemoved
// @func : DebugPrintBefore
// @func : DebugPrintAfter
// @func : print

class Lightcone{
public:
    Lightcone();
    virtual ~Lightcone();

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
    void onFirstBasiclightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstSkilllightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstSkillBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstSkillShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstSkillHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimatelightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstUltimateBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimateShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimateHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstFollowUpAttacklightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    //１番最後のキャラクターの処理　主に敵全体を引数に持ち、確認する
    void onLastBasiclightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastSkilllightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastSkillBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastSkillShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastSkillHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimatelightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastUltimateBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimateShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimateHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastFollowUpAttacklightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    //critが発生したとき(１回)
    void onCriticalHitlightcone(BattleContext& ctx, Enemy* enemy, bool isCrit, CharacterID characterId);
    //onInspectEnemyのみ
    void onFirstInspectEnemylightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);
    void onLastInspectEnemylightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);
    //敵から攻撃を受けたときに
    void onHitlightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);
    //死亡したとき
    void onDeathlightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId);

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

    virtual void DebugPrintBefore(BattleContext& ctx) {};
    virtual void DebugPrintAfter(BattleContext& ctx) {};
    void print() const;


};