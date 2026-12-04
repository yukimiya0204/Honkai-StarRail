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
    virtual void onEquip(CharacterID characterId) {};
    virtual void onBattleStart(CharacterID characterId) {};
    //ターン開始時、後
    virtual void onTurnStart(CharacterID characterId) {};
    virtual void onTurnEnd(std::vector<Enemy*>& targetEnemies, CharacterID characterId) {};
    //自身のターン開始時、後
    virtual void onMyTurnStart(CharacterID characterId) {};
    virtual void onMyTurnEnd(std::vector<Enemy*>& targetEnemies, CharacterID characterId) {};

    //１番最初のキャラクターの処理　主に敵全体を引数に持つ
    void onFirstBasiclightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstSkilllightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstSkillBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstSkillShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstSkillHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimatelightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onFirstUltimateBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimateShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstUltimateHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onFirstFollowUpAttacklightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    //１番最後のキャラクターの処理　主に敵全体を引数に持ち、確認する
    void onLastBasiclightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastSkilllightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastSkillBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastSkillShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastSkillHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimatelightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    void onLastUltimateBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimateShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastUltimateHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId);
    void onLastFollowUpAttacklightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId);
    //critが発生したとき(１回)
    void onCriticalHitlightcone(Enemy* enemy, bool isCrit, CharacterID characterId);
    //onInspectEnemyのみ
    void onFirstInspectEnemylightcone(Enemy* enemy, CharacterID characterId);
    void onLastInspectEnemylightcone(Enemy* enemy, CharacterID characterId);
    //敵から攻撃を受けたときに
    void onHitlightcone(Enemy* enemy, CharacterID characterId);
    //死亡したとき
    void onDeathlightcone(Enemy* enemy, CharacterID characterId);

    //CからEへ持続ダメージを与えるとき
    virtual void onDoT(Enemy* enemy, CharacterID characterId) {};
    virtual void onDoTEnd(Enemy* enemy, CharacterID characterId) {};
    //EからCへ持続ダメージを与えるとき
    virtual void onDoTTaken(Enemy* enemy, CharacterID characterId) {};
    virtual void onDoTTakenEnd(Enemy* enemy, CharacterID characterId) {};

protected:
    //攻撃手段に関する関数
    //すべての攻撃に共通
    virtual void onAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //通常攻撃時、後
    virtual void onBasicAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerBasicAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onBasicAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerBasicAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //スキル使用時、後
    virtual void onSkill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerSkill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onSkillEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerSkillEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onSkillToCharacter(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerSkillToCharacter(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onSkillToCharacterEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerSkillToCharacterEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //奥義使用時、後
    virtual void onUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onUltimateToCharacter(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerUltimateToCharacter(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onUltimateToCharacterEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerUltimateToCharacterEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //追加攻撃時、後
    virtual void onFollowUpAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerFollowUpAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onFollowUpAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerFollowUpAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //敵の中身を見て判断する関数
    virtual void onInspectEnemy(Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerInspectEnemy(Enemy* enemy, CharacterID characterId) { onInspectEnemy(enemy, characterId); };
    virtual void onInspectEnemyEnd(Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerInspectEnemyEnd(Enemy* enemy, CharacterID characterId) { onInspectEnemyEnd(enemy, characterId); };
    

    //味方に関する関数
    //回復されたとき　したとき
    virtual void onHeal(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerHeal(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onHealEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerHealEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //シールドを追加したとき
    virtual void onShield(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerShield(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onShieldEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    virtual void onWarmerShieldEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) {};
    //死亡したとき
    virtual void onDeath(Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerDeath(Enemy* enemy, CharacterID characterId) {};
    //会心が発生したとき
    virtual void onCriticalHit(Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerCriticalHit(Enemy* enemy, CharacterID characterId) {};
    virtual void onCriticalHitOnAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerCriticalHitOnAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    
    //敵に関する関数
    //敵を倒したとき
    virtual void onKill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerKill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    //敵から攻撃を受けたとき
    virtual void onHit(Enemy* enemy, CharacterID characterId) {};
    virtual void onWarmerHit(Enemy* enemy, CharacterID characterId) {};
    //敵が弱点撃破されたとき
    virtual void onBreakEff(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    virtual void onWarmerBreakEff(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) {};
    
    
    //バフ・デバフ関連関数
    virtual void onDebuffApplied(Enemy* enemy, CharacterID characterId) {};
    virtual void onDebuffRemoved(Enemy* enemy, CharacterID characterId) {};
    //デバック表示

    virtual void DebugPrintBefore() {};
    virtual void DebugPrintAfter() {};
    void print() const;


};