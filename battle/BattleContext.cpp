#include "BattleContext.h"
#include "../character/Character.h"
#include "../enemy/Enemy.h"

Character* BattleContext::getCharacterById(Unit_ID id) const {
    for(auto* c : party) { // メンバ変数の party を使用
        if(c->id == id) return c;
    }
    return nullptr;
}

Enemy* BattleContext::getEnemyById(Unit_ID id) const {
    for(auto* e : enemies) { // メンバ変数の enemies を使用
        if(e->id == id) return e;
    }
    return nullptr;
}

Status* BattleContext::getStatusById(Unit_ID id) const {
    Character* c = getCharacterById(id);
    if(c != nullptr) return &c->status;

    Enemy* e = getEnemyById(id);
    if(e != nullptr) return &e->status;

    return nullptr;
}