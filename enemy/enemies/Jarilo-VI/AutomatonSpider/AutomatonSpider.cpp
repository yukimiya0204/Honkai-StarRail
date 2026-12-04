#include "AutomatonSpider.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

AutomatonSpider::AutomatonSpider()
{
    name = "AutomatonSpider";
    id = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    ramPercent = 2.0f;
    isModule = false;
    
    status = CharacterJson::loadEnemyStatus(name);

    CharacterJson::loadEnemyWeakness(name, weakList,weakCount);
}

AutomatonSpider::~AutomatonSpider()
{
}


void AutomatonSpider::act() {
    //自己爆発モジュール状態なら自爆
    if(isModule){
        AutomatonSpider::SelfExplotionModule_Act();
        return;
    }
    int select = RandomGen::getRandomInt(RAM, AUTOMATONSPIDER_MAX);
    printf("[AutmatonSpider] select = %d\n", select);
    if(select == RAM){
     AutomatonSpider::Ram_Act();
     return;
    }else if(select == TIMEMODULE){
        if(isModule){
            printf("[AutomatonSpider] 自己爆発モジュール状態\n");
        }else{
            printf("isModuleをtrue\n");
            isModule = true;
        }
        return;
    }
}

//通常攻撃
void AutomatonSpider::Ram_Act(){

    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    float dmg = 0.0f;

    int idx = mDamageCalc.AggroTargetSelect(party);  
   
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->status.name.c_str());

    dmg = mDamageCalc.EnemyDamage(target, this, ActType_2, -1, false, 0.0f, 0.0f);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), false, static_cast<int>(dmg), "EtoC", "enemy");
    target->takeDamage((int)dmg, id, enemy_id, ELEMENT_PHYSICAL);
    
    onAttack(*target, idx);
}

//自爆モジュール
void AutomatonSpider::SelfExplotionModule_Act(){
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    BattleSimulator& sim = g_ctx->getBattleSimulator();
    float dmg = 0.0f;

    int idx = mDamageCalc.AggroTargetSelect(party);  

    Character* target = party[idx];
    std::vector<Character*> targets = g_ctx->getAdjacentCharacters(target, idx);

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->status.name.c_str());
    
    dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), false, static_cast<int>(dmg), "EtoC", "enemy");
    target->takeDamage((int)dmg, id, enemy_id, ELEMENT_FIRE);
        printf("爆発モジュール起動\n");


    for(auto & t : targets){
        printf("[SelfExplotionModule_Act] %s\n", t->status.name.c_str());
        dmg = mDamageCalc.EnemyDamage(t, this, ActType_1, -1, false, 0.0f, 0.0f);
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(t), false, static_cast<int>(dmg), "EtoC", "enemy");
        t->takeDamage((int)dmg, id, enemy_id, ELEMENT_FIRE);
    }

    status.CurrentHp = 0;
}


//死んだらモジュール
void AutomatonSpider::IfKilledEnemy() {
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    float dmg = 0.0f;

    Enemy* leftEnemy = g_ctx->getLeftEnemyByIndex(g_ctx->getEnemyIndex(this));
    Enemy* rightEnemy = g_ctx->getRightEnemyByIndex(g_ctx->getEnemyIndex(this));

    // 2. 隣接する敵（例: 左右のインデックス）にダメージを与える
    if(leftEnemy != nullptr && leftEnemy->isAlive()) {
        dmg = mDamageCalc.EnemyDamage(nullptr, this, ActType_3, -1, false, 0.0f, 0.0f);
        if(leftEnemy->isTargetable()) {   
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(leftEnemy), false, static_cast<int>(dmg), "EtoE", "enemy");
            leftEnemy->takeDamage(0, nullptr, "splash");
        }
        else
        {
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(leftEnemy), false, static_cast<int>(dmg), "EtoE", "enemy");
            leftEnemy->takeDamage(static_cast<int>(dmg), nullptr, "splash");
        }
    }

    if(rightEnemy != nullptr && rightEnemy->isAlive()) {
        dmg = mDamageCalc.EnemyDamage(nullptr, this, ActType_4, -1, false, 0.0f, 0.0f);
        if(rightEnemy->isTargetable()) {   
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(rightEnemy), false, static_cast<int>(dmg), "EtoE", "enemy");
            rightEnemy->takeDamage(0, nullptr, "splash");
        }
        else
        {
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(rightEnemy), false, static_cast<int>(dmg), "EtoE", "enemy");
            rightEnemy->takeDamage(static_cast<int>(dmg), nullptr, "splash");
        }
    }

}
