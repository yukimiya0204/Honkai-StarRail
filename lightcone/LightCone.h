#pragma once

#include <string>
#include <vector>

#include "../common/Types.h"
#include "../common/Element.h"
#include "../character/Status.h"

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

    Status          baseStatus;
    //戦闘開始時
    virtual void onEquip(Character* character) {};
    virtual void onBattleStart(Character* character, BattleContext& ctx) {};

    //攻撃手段に関する関数
    //通常攻撃時、後
    virtual void onBasicAttack(Character* character, BattleContext& ctx) {};
    virtual void onBasicAttackEnd(Character* character, BattleContext& ctx) {};
    //スキル使用時、後
    virtual void onSkill(Character* character, BattleContext& ctx) {};
    virtual void onSkillEnd(Character* character, BattleContext& ctx) {};
    //奥義使用時、後
    virtual void onUltimate(Character* character, BattleContext& ctx) {};
    virtual void onUltimateEnd(Character* character, BattleContext& ctx) {};
    //ターン開始時、後
    virtual void onTurnStart(Character* character, BattleContext& ctx) {};
    virtual void onTurnEnd(Character* character, BattleContext& ctx) {};
    
    //敵に関する関数
    //敵を倒したとき
    virtual void onKill(Character* character, BattleContext& ctx) {};
    virtual void onWarmerKill(Character* character, BattleContext& ctx) {};
    //敵から攻撃を受けたとき
    virtual void onHit(Character* character, BattleContext& ctx) {};
    virtual void onWarmerHit(Character* character, BattleContext& ctx) {};
    //敵が弱点撃破されたとき
    virtual void onBreakEff(Character* character, BattleContext& ctx) {};
    virtual void onWarmerBreakEff(Character* character, BattleContext& ctx) {};
    //デバック表示

    virtual void DebugPrintBefore(Character* character) {};
    virtual void DebugPrintAfter(Character* character) {};
    void print() const;


};