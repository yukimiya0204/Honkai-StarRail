#pragma once

#include <vector>
#include "../character/Status.h"


// ここではクラスの前方宣言だけを行う
class Character;
class Enemy;
class BattleSimulator;
class ActionPoints;
// Unit_IDの型に合わせて適宜変更してください

struct BattleContext {
    std::vector<Character*>& party;
    std::vector<Enemy*>&     enemies;
    BattleSimulator&         sim;
    ActionPoints&            ap;

    // コンストラクタを追加
    BattleContext(std::vector<Character*>& p, std::vector<Enemy*>& e, BattleSimulator& s, ActionPoints& a)
        : party(p), enemies(e), sim(s), ap(a) {}

    // 宣言だけをここに置く
    Character* getCharacterById(Unit_ID id) const;
    Enemy* getEnemyById(Unit_ID id) const;
    Status* getStatusById(Unit_ID id) const;
};

/*// battle/BattleContext.h
#pragma once

#include "../character/Character.h"
#include "../enemy/Enemy.h"
#include "BattleSimulator.h"
#include "ActionPoints.h"
#include <vector>

struct BattleContext {
    std::vector<Character*>& party;
    std::vector<Enemy*>&     enemies;
    BattleSimulator&         sim;
    ActionPoints&            ap;

    // IDからキャラを取得
    Character* getCharacterById(Unit_ID id) const {
        for(auto& c : party){
            if(c->id == id) return c;
        }
        return nullptr;
    }

    // IDから敵を取得
    Enemy* getEnemyById(Unit_ID id) const {
        for(auto& e : enemies){
            if(e->id == id) return e;
        }
        return nullptr;
    }

    // IDからステータスを取得（キャラ・敵両方対応）
    Status* getStatusById(Unit_ID id) const {
        Character* c = getCharacterById(id);
        if(c != nullptr) return &c->status;

        Enemy* e = getEnemyById(id);
        if(e != nullptr) return &e->status;

        return nullptr;
    }
};
*/