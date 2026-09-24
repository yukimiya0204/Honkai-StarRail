#pragma once

#include <string>
#include <vector>

#include "../common/Types.h"
#include "../common/Element.h"
#include "../character/Status.h"
#include "../common/Math.h"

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
    virtual void onEquip(Character* character) {};
    virtual void onBattleStart(Character* character, BattleContext& ctx) {};

    //攻撃手段に関する関数
    //すべての攻撃に共通
    virtual void onAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //通常攻撃時、後
    virtual void onBasicAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onBasicAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //スキル使用時、後
    virtual void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onSkillEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //奥義使用時、後
    virtual void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onUltimateEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //追加攻撃時、後
    virtual void onFollowUpAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onFollowUpAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //敵の中身を見て判断する関数
    virtual void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //ターン開始時、後
    virtual void onTurnStart(Character* character, BattleContext& ctx) {};
    virtual void onTurnEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //自身のターン開始時、後
    virtual void onMyTurnStart(Character* character, BattleContext& ctx) {};
    virtual void onMyTurnEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};

    //味方に関する関数
    //回復されたとき　したとき
    virtual void onHeal(Character* character, BattleContext& ctx) {};
    virtual void onHealEnd(Character* character, Character* target, BattleContext& ctx) {};
    //死亡したとき
    virtual void onDeath(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerDeath(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //会心が発生したとき
    virtual void onCriticalHit(Character* character, BattleContext& ctx) {};
    virtual void onWarmerCriticalHit(Character* character, BattleContext& ctx, Enemy* enemy) {};
    
    //敵に関する関数
    //敵を倒したとき
    virtual void onKill(Character* character, BattleContext& ctx) {};
    virtual void onWarmerKill(Character* character, BattleContext& ctx) {};
    //敵から攻撃を受けたとき
    virtual void onHit(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerHit(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //敵が弱点撃破されたとき
    virtual void onBreakEff(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onWarmerBreakEff(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //CからEへ持続ダメージを与えるとき
    virtual void onDoT(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onDoTEnd(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //EからCへ持続ダメージを与えるとき
    virtual void onDoTTaken(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onDoTTakenEnd(Character* character, BattleContext& ctx, Enemy* enemy) {};
    
    //バフ・デバフ関連関数
    virtual void onDebuffApplied(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onDebuffRemoved(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //デバック表示

    virtual void DebugPrintBefore(Character* character) {};
    virtual void DebugPrintAfter(Character* character) {};
    void print() const;


};