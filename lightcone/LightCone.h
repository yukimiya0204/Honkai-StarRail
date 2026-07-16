#pragma once

#include <string>
#include <vector>

#include "../common/Types.h"
#include "../common/Element.h"
#include "../character/Status.h"

class Character;
class Enemy;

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

    //攻撃手段に関する関数
    //通常攻撃時、後
    virtual void onBasicAttack(Character* character, std::vector<Enemy*>& enemies) {};
    virtual void onBasicAttackEnd(Character* character, std::vector<Enemy*>& enemies) {};
    //スキル使用時、後
    virtual void onSkill(Character* character, std::vector<Enemy*>& enemies) {};
    virtual void onSkillEnd(Character* character, std::vector<Enemy*>& enemies) {};
    //奥義使用時、後
    virtual void onUltimate(Character* character, std::vector<Enemy*>& enemies) {};
    virtual void onUltimateEnd(Character* character, std::vector<Enemy*>& enemies) {};
    //ターン開始時、後
    virtual void onTurnStart(Character* character, std::vector<Enemy*>& enemies) {};
    virtual void onTurnEnd(Character* character, std::vector<Enemy*>& enemies) {};
    
    //敵に関する関数
    //敵を倒したとき
    virtual void onKill(Character* character, std::vector<Enemy*>& enemies) {};
    //敵から攻撃を受けたとき
    virtual void onHit(Character* character, std::vector<Enemy*>& enemies) {};
    //敵が弱点撃破されたとき
    virtual void onBreakEff(Character* character, std::vector<Enemy*>& enmeies) {};
    //デバック表示

    virtual void DebugPrintBefore(Character* character) {};
    virtual void DebugPrintAfter(Character* character) {};
    void print() const;


};