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
    //敵の中身を見て判断する関数
    virtual void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //ターン開始時、後
    virtual void onTurnStart(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onTurnEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    //自身のターン開始時、後
    virtual void onMyTurnStart(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};
    virtual void onMyTurnEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) {};

    //敵に関する関数
    //敵を倒したとき
    virtual void onKill(Character* character, BattleContext& ctx) {};
    virtual void onWarmerKill(Character* character, BattleContext& ctx) {};
    //敵から攻撃を受けたとき
    virtual void onHit(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerHit(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //敵が弱点撃破されたとき
    virtual void onBreakEff(Character* character, BattleContext& ctx, Enemy* enemy) {};
    virtual void onWarmerBreakEff(Character* character, BattleContext& ctx, Enemy* enemy) {};
    //デバック表示

    virtual void DebugPrintBefore(Character* character) {};
    virtual void DebugPrintAfter(Character* character) {};
    void print() const;


};