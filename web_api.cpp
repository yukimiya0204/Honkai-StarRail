// web_api.cpp
#include <emscripten/emscripten.h>
#include <string>
#include <vector>
#include <sstream>

#include "character/CharacterFactory.h"
#include "enemy/enemies/SlimeEnemy.h"
#include "battle/BattleSimulator.h"
#include "battle/ActionPoints.h"

static std::vector<Character*> party;
static std::vector<Enemy*>     enemies;
static BattleSimulator         sim;
static ActionPoints            ap;

extern "C" {

EMSCRIPTEN_KEEPALIVE
void initBattle(){
    CharacterFactory::destroyParty(party);
    for(auto& e : enemies) delete e;
    enemies.clear();

    party = CharacterFactory::createParty({"Himeko"});

    SlimeEnemy* s1 = new SlimeEnemy();
    s1->id = 100;
    enemies.push_back(s1);

    for(auto& c : party)   ap.Add_Character(c);
    for(auto& e : enemies) ap.Add_Enemy(e);
}

EMSCRIPTEN_KEEPALIVE
const char* getBattleState(){
    static std::string result;
    std::ostringstream ss;

    ss << "{\"party\":[";
    for(int i = 0; i < (int)party.size(); i++){
        Character* c = party[i];
        if(i > 0) ss << ",";
        ss << "{"
           << "\"name\":\"" << c->name << "\","
           << "\"hp\":"    << c->status.CurrentHp << ","
           << "\"maxHp\":" << c->status.MaxHp << ","
           << "\"ep\":"    << (int)c->status.CurrentEP << ","
           << "\"maxEp\":" << (int)c->status.MaxEP << ","
           << "\"sp\":"    << sim.SkillPoints
           << "}";
    }
    ss << "],\"enemies\":[";
    for(int i = 0; i < (int)enemies.size(); i++){
        Enemy* e = enemies[i];
        if(i > 0) ss << ",";
        ss << "{"
           << "\"name\":\"" << e->name << "\","
           << "\"hp\":"         << e->status.CurrentHp << ","
           << "\"maxHp\":"      << e->status.MaxHp << ","
           << "\"toughness\":"  << e->status.Toughness << ","
           << "\"maxToughness\":" << e->status.MaxToughness
           << "}";
    }
    ss << "]}";

    result = ss.str();
    return result.c_str();
}

EMSCRIPTEN_KEEPALIVE
void doBasicAttack(int charIndex, int enemyIndex){
    if(charIndex  < 0 || charIndex  >= (int)party.size())   return;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return;

    Character* c = party[charIndex];
    sim.ProcessCharacter(c, 'q', enemyIndex, enemies);
    sim.removeDeadEnemy(enemies, ap);
}

EMSCRIPTEN_KEEPALIVE
void doSkill(int charIndex, int enemyIndex){
    if(charIndex  < 0 || charIndex  >= (int)party.size())   return;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return;
    if(!sim.canUseSkill()) return;

    Character* c = party[charIndex];
    sim.ProcessCharacter(c, 'e', enemyIndex, enemies);
    sim.removeDeadEnemy(enemies, ap);
}

EMSCRIPTEN_KEEPALIVE
void doUltimate(int charIndex){
    if(charIndex < 0 || charIndex >= (int)party.size()) return;
    Character* c = party[charIndex];
    if(c->canUseUltimate()){
        c->useUltimate(enemies);
        sim.removeDeadEnemy(enemies, ap);
    }
}

EMSCRIPTEN_KEEPALIVE
int checkBattleResult(){
    if(enemies.empty()) return 1;
    bool allDead = true;
    for(auto& c : party){
        if(c->isAlive()){ allDead = false; break; }
    }
    if(allDead) return 2;
    return 0;
}

// web_api.cpp に追加

// 利用可能なキャラ一覧を返す
EMSCRIPTEN_KEEPALIVE
const char* getAvailableCharacters(){
    static std::string result;
    result = "[\"Himeko\",\"Seele\"]";
    return result.c_str();
}

// 利用可能な敵一覧を返す
EMSCRIPTEN_KEEPALIVE
const char* getAvailableEnemies(){
    static std::string result;
    result = "[\"Slime\",\"Boss\"]";
    return result.c_str();
}

// 選択したキャラ・敵で戦闘を初期化
EMSCRIPTEN_KEEPALIVE
void initBattleWithSelection(
    const char* charName1,
    const char* enemyName1,
    int enemyCount
){
    for(auto& c : party) delete c;
    party.clear();
    for(auto& e : enemies) delete e;
    enemies.clear();
    ap = ActionPoints();

    // キャラ生成
    std::string cName(charName1);
    party = CharacterFactory::createParty({cName});

    // 敵生成
    std::string eName(enemyName1);
    for(int i = 0; i < enemyCount; i++){
        Enemy* e = nullptr;
        if(eName == "Slime"){
            e = new SlimeEnemy();
       // } else if(eName == "Boss"){
         //   e = new Boss();
        } else {
            e = new SlimeEnemy();
        }
        e->id = ENEMY_ID_BASE + i;
        enemies.push_back(e);
    }

    for(auto& c : party)   ap.Add_Character(c);
    for(auto& e : enemies) ap.Add_Enemy(e);
}

} // extern "C"