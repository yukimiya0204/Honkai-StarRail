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

Character* BattleContext::getCharacterByLightCone(const LightCone& lightCone) const {
    for(auto* c : party) {
        if(c->lightCone == &lightCone) return c;
    }
    return nullptr;
}

Character* BattleContext::getCharacterByLightConeId(Unit_ID lightConeId) const {
    for(auto* c : party) { // メンバ変数の party を使用
        if(c->lightCone->id == lightConeId) return c;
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

std::vector<Enemy*>& BattleContext::getAdjacentTargets(Enemy* e, int selectEnemy)
{
    
    static std::vector<Enemy*> targets;
    targets.clear();
    std::vector<Enemy*>& enemies = getEnemies();
    int size = (int)enemies.size();

    if(selectEnemy -1 >= 0){
        targets.push_back(enemies[selectEnemy - 1]);
    }

    if(selectEnemy + 1 < size){
        targets.push_back(enemies[selectEnemy + 1]);
    }
    
    return targets;
}

std::vector<Character*>& BattleContext::getAdjacentCharacters(Character* c, int selectEnemy)
{
    static std::vector<Character*> targets;
    targets.clear();
    std::vector<Character*>& party = getParty();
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
std::vector<Enemy*>& BattleContext::returnTarget(Character* c, int input, int selectEnemy){

        std::vector<Enemy*>& enemies = getEnemies();
        static std::vector<Enemy*> targetEnemies;
        targetEnemies.clear();
        
        //printf("c : %d nametoid : %d\n", c->id, JsonLoader::nameToId("Seele"));
        //printf("[returnTarget] %s\n", enemies[selectEnemy]->name.c_str());
    
    //ゼーレ
    if(c->id == JsonLoader::nameToId("Seele") && input == 'q'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy);
        return targetEnemies;
    }else if(c->id == JsonLoader::nameToId("Seele") && input == 'e'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy);
        return targetEnemies;
    //姫子
    }else if(c->id == JsonLoader::nameToId("Himeko") && input == 'q'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy);
        return targetEnemies;
    }else if(c->id == JsonLoader::nameToId("Himeko") && input == 'e'){
        targetEnemies.push_back(enemies[selectEnemy]);
        debugReturnTarget(targetEnemies, selectEnemy);
        targetEnemies = getAdjacentTargets(enemies[selectEnemy], selectEnemy);
        debugReturnTarget(targetEnemies, selectEnemy);
        return targetEnemies;
    }else{
        return targetEnemies;
    }
}

void BattleContext::debugReturnTarget(std::vector<Enemy*>& targetEnemies, int selectEnemy){
    std::vector<Enemy*>& enemies = getEnemies();
    if(targetEnemies.empty()){
        printf("[debugreturnTarget] empty\n");
    }
}

