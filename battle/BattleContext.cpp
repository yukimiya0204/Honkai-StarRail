#include "BattleContext.h"
#include "BattleSimulator.h"
#include "ActionPoints.h"
#include "../loader/JsonLoader.h"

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

int BattleContext::getCharacterIndex(Character* c) const {
    for(int i = 0; i < (int)party.size(); i++) {
        if(party[i] == c) return i;
    }
    return -1; // 見つからなかった場合
}

int BattleContext::getEnemyIndex(Enemy* e) const {
    for(int i = 0; i < (int)enemies.size(); i++) {
        if(enemies[i] == e) return i;
    }
    return -1; // 見つからなかった場合
}

std::vector<Enemy*> BattleContext::getAdjacentTargets(Enemy* e,
     BattleContext& ctx, int selectEnemy)
{
    
    std::vector<Enemy*> targets;
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    int size = (int)enemies.size();

    if(selectEnemy -1 >= 0){
        targets.push_back(enemies[selectEnemy - 1]);
    }

    if(selectEnemy + 1 < size){
        targets.push_back(enemies[selectEnemy + 1]);
    }
    
    return targets;
}

std::vector<Character*> BattleContext::getAdjacentCharacters(Character* c,
     BattleContext& ctx, int selectEnemy)
{
    std::vector<Character*> targets;
    std::vector<Character*>& party = ctx.getParty();
    int size = (int)party.size();

    if(selectEnemy -1 >= 0){
        targets.push_back(party[selectEnemy - 1]);
    }

    if(selectEnemy + 1 < size){
        targets.push_back(party[selectEnemy + 1]);
    }
    
    return targets;
}

//通常攻撃とスキルによる攻撃を受ける敵の配列　ultは別
std::vector<Enemy*> BattleContext::returnTarget(Character* c, int input, int selectEnemy, 
    BattleContext& ctx){

        std::vector<Enemy*>& enemies = ctx.getEnemies();
        std::vector<Enemy*> targetEnemies;
        
        //printf("c : %d nametoid : %d\n", c->id, JsonLoader::nameToId("Seele"));
        //printf("[returnTarget] %s\n", enemies[selectEnemy]->name.c_str());
    
    //ゼーレ
    if(c->id == JsonLoader::nameToId("Seele") && input == 'q'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy, ctx);
        return targetEnemies;
    }else if(c->id == JsonLoader::nameToId("Seele") && input == 'e'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy, ctx);
        return targetEnemies;
    //姫子
    }else if(c->id == JsonLoader::nameToId("Himeko") && input == 'q'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy, ctx);
        return targetEnemies;
    }else if(c->id == JsonLoader::nameToId("Himeko") && input == 'e'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy, ctx);
        targetEnemies = getAdjacentTargets(enemies[selectEnemy], ctx, selectEnemy);
        debugReturnTarget(targetEnemies, selectEnemy, ctx);
        return targetEnemies;
    }else{
        return targetEnemies;
    }
}

void BattleContext::debugReturnTarget(std::vector<Enemy*>& targetEnemies, int selectEnemy, BattleContext& ctx){
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    if(targetEnemies.empty()){
        printf("[debugreturnTarget] empty\n");
    }
}

std::vector<Character*>& BattleContext::getParty() {
    return party;
}

std::vector<Enemy*>& BattleContext::getEnemies() {
    return enemies;
}

BattleSimulator& BattleContext::getBattleSimulator() {
    return battleSimulator;
}

ActionPoints& BattleContext::getActionPoints() {
    return actionPoints;
}