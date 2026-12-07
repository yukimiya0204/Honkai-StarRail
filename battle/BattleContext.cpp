#include "BattleContext.h"
#include "BattleSimulator.h"
#include "ActionPoints.h"
#include "..\character\Character.h"
#include "..\enemy\Enemy.h"
#include "..\lightcone\Lightcone.h"
#include "..\loader\JsonLoader.h"
#include "..\character\characters\destruction\Blade\Blade.h"

BattleContext* g_ctx = nullptr;   // グローバルポインタの定義（実体）

BattleContext::BattleContext(std::vector<Character*>& p, std::vector<Enemy*>& e, BattleSimulator& sim, ActionPoints& ap) 
        : party(p), enemies(e), battleSimulator(sim), actionPoints(ap) {
        }

Character* BattleContext::getRightCharacterByIndex(int index) const {
    if(index + 1 < (int)party.size()) {
        return party[index + 1];
    }
    return nullptr;
}

Character* BattleContext::getLeftCharacterByIndex(int index) const {
    if(index - 1 >= 0) {
        return party[index - 1];
    }
    return nullptr;
}


Character* BattleContext::getCharacterById(CharacterID id) const {
    for(auto* c : party) { 
        if(c->id == id) return c;
    }
    return nullptr;
}

Character* BattleContext::getCharacterByName(std::string name, CharacterID character_id) const{
    for(auto* c : party)
    {
        if(c->status.name == name && c->id == character_id)
            return c;
    }

    return nullptr;

}


Character* BattleContext::getCharacterBylightcone(const Lightcone& lightcone) const {
    for(auto* c : party) {
        if(c->lightcone == &lightcone) return c;
    }
    return nullptr;
}

Character* BattleContext::getCharacterBylightconeId(lightconeID lightconeId) const {
    for(auto* c : party) {
        if(c->lightcone->id == lightconeId) return c;
    }
    return nullptr;
}

//敵から見た右
Enemy* BattleContext::getRightEnemyByIndex(int index) const {
    if(index - 1 >= 0) {
        return enemies[index - 1];
    }
    return nullptr;
}
//敵から見た左
Enemy* BattleContext::getLeftEnemyByIndex(int index) const {
    if(index + 1 < (int)enemies.size()) {
        return enemies[index + 1];
    }
    return nullptr;
}

Enemy* BattleContext::getEnemyById(CharacterID id, Unit_ID enemy_id) const {
    for(auto* e : enemies) { 
        if(e->id == id && e->enemy_id == enemy_id) return e;
    }
    return nullptr;
}

Status* BattleContext::getCharStatusById(CharacterID id) const {
    Character* c = getCharacterById(id);
    if(c != nullptr) return &c->status;
    return nullptr;
}

Status* BattleContext::getEnemyStatusById(CharacterID id, Unit_ID enemy_id) const {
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

    if(selectEnemy < 0 || selectEnemy >= (int)enemies.size()){
        return targetEnemies;
    }

    //通常攻撃はどのキャラクターも選択した敵単体が対象
    if(input == 'b'){
        if(c->id == JsonLoader::nameToId("Blade")){
            Blade* blade = static_cast<Blade*>(c);
            if(blade->isHellscape()){
                std::vector<Enemy*>& adjacent = getAdjacentTargets(enemies[selectEnemy], selectEnemy);
                targetEnemies.insert(targetEnemies.end(), adjacent.begin(), adjacent.end());
            }
            else
            {
                targetEnemies.push_back(enemies[selectEnemy]);
            }
        }
        else {
            targetEnemies.push_back(enemies[selectEnemy]);
        }
        return targetEnemies;
    }

    if(input == 'e'){
        //クラーラ：スキルは敵全体
        if(c->id == JsonLoader::nameToId("Clara")){
            for(auto* e : enemies) targetEnemies.push_back(e);
        }
        //姫子・カフカ：スキルは選択した敵とその隣接敵
        else if(c->id == JsonLoader::nameToId("Himeko") ||
                c->id == JsonLoader::nameToId("Kafka")){
            targetEnemies.push_back(enemies[selectEnemy]);
            std::vector<Enemy*>& adjacent = getAdjacentTargets(enemies[selectEnemy], selectEnemy);
            targetEnemies.insert(targetEnemies.end(), adjacent.begin(), adjacent.end());
        }
        //ゼーレ・彦卿・銀狼強化版・ヴェルト・ジェパード：スキルは選択した敵単体
        else if(c->id == JsonLoader::nameToId("Seele")     ||
                c->id == JsonLoader::nameToId("Yanqing")   ||
                c->id == JsonLoader::nameToId("SilverWolf") ||
                c->id == JsonLoader::nameToId("Welt")      ||
                c->id == JsonLoader::nameToId("Gepard")){
            targetEnemies.push_back(enemies[selectEnemy]);
        }
        //ブローニャ・白露・停雲・刃：スキルは味方対象のため敵は対象なし
        debugReturnTarget(targetEnemies, selectEnemy);
        return targetEnemies;
    }

    return targetEnemies;
}


void BattleContext::debugReturnTarget(std::vector<Enemy*>& targetEnemies, int selectEnemy){
    std::vector<Enemy*>& enemies = getEnemies();
    if(targetEnemies.empty()){
        printf("[debugreturnTarget] empty\n");
    }
}
