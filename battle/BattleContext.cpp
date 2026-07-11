#include "BattleContext.h"
#include "../character/Character.h"
#include "../enemy/Enemy.h"
#include "../battle/BattleSimulator.h"
#include "../battle/ActionPoints.h"

Character* BattleContext::getCharacterById(Unit_ID id) const {
    for(auto* c : party) {
        if(c->id == id) return c;
    }
    return nullptr;
}

Enemy* BattleContext::getEnemyById(Unit_ID id) const {
    for(auto* e : enemies) {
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