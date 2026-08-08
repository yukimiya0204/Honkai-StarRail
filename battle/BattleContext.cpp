#include "BattleContext.h"
#include "../character/Character.h"
#include "../enemy/Enemy.h"

Character* BattleContext::getCharacterById(Unit_ID id) const {
    for(auto* c : party) { // メンバ変数の party を使用
        if(c->id == id) return c;
    }
    return nullptr;
}

Enemy* BattleContext::getEnemyById(Unit_ID id, Unit_ID enemy_id) const {
    for(auto* e : enemies) { // メンバ変数の enemies を使用
        if(e->id == id && e->enemy_id == enemy_id) return e;
    }
    return nullptr;
}

Status* BattleContext::getCharStatusById(Unit_ID id) const {
    Character* c = getCharacterById(id);
    if(c != nullptr) return &c->status;
    return nullptr;
}

Status* BattleContext::getEnemyStatusById(Unit_ID id, Unit_ID enemy_id) const {
    Enemy* e = getEnemyById(id, enemy_id);
    if(e != nullptr) return &e->status;

    return nullptr;
}