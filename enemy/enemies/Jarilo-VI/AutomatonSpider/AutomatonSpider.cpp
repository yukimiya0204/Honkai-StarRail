#include "AutomatonSpider.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

AutomatonSpider::AutomatonSpider()
{
    name = "AutomatonSpider";
    id = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    RamPercent = 2.0f;
    isModule = false;
    
    status = CharacterJson::loadEnemyStatus(name);

    CharacterJson::loadEnemyWeakness(name, weakList,weakCount);
}

AutomatonSpider::~AutomatonSpider()
{
}


void AutomatonSpider::act(BattleContext& ctx) {
    //自己爆発モジュール状態なら自爆
    if(isModule){
        AutomatonSpider::SelfExplotionModule_Act(ctx);
        return;
    }
    int select = RandomGen::getRandomInt(RAM, AUTOMATONSPIDER_MAX);
    printf("[AutmatonSpider] select = %d\n", select);
    if(select == RAM){
     AutomatonSpider::Ram_Act(ctx);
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
void AutomatonSpider::Ram_Act(BattleContext& ctx){

    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg = 0.0f;

    int idx = mDamageCalc.AggroTargetSelect(party);  
   
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->status.name.c_str());

    dmg = mDamageCalc.EnemyDamage(target, this, ActType_2, -1, false, 0.0f, 0.0f, ctx);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), static_cast<int>(dmg), false, "EtoC", "enemy_basic");
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
    
    onAttack(*target, ctx, idx);
}

//自爆モジュール
void AutomatonSpider::SelfExplotionModule_Act(BattleContext& ctx){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    BattleSimulator& sim = ctx.getBattleSimulator();
    float dmg = 0.0f;

    int idx = mDamageCalc.AggroTargetSelect(party);  

    Character* target = party[idx];
    std::vector<Character*> targets = ctx.getAdjacentCharacters(target, idx);

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->status.name.c_str());
    
    dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f, ctx);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), static_cast<int>(dmg), false, "EtoC", "enemy_basic");
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_FIRE);
        printf("爆発モジュール起動\n");


    for(auto & t : targets){
        printf("[SelfExplotionModule_Act] %s\n", t->status.name.c_str());
        dmg = mDamageCalc.EnemyDamage(t, this, ActType_1, -1, false, 0.0f, 0.0f, ctx);
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(t), static_cast<int>(dmg), false, "EtoC", "enemy_basic");
        t->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_FIRE);
    }

    status.CurrentHp = 0;
}


//死んだらモジュール
void AutomatonSpider::IfKilledEnemy(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg = 0.0f;

    Enemy* leftEnemy = ctx.getLeftEnemyByIndex(ctx.getEnemyIndex(this));
    Enemy* rightEnemy = ctx.getRightEnemyByIndex(ctx.getEnemyIndex(this));

    // 2. 隣接する敵（例: 左右のインデックス）にダメージを与える
    if(leftEnemy != nullptr && leftEnemy->isAlive()) {
        dmg = mDamageCalc.EnemyDamage(nullptr, this, ActType_3, -1, false, 0.0f, 0.0f, ctx);
        if(leftEnemy->isTargetable()) {   
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(leftEnemy), static_cast<int>(dmg), false, "EtoE", "enemy_basic");
            leftEnemy->takeDamage(0, nullptr, "splash", ctx);
        }
        else
        {
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(leftEnemy), static_cast<int>(dmg), false, "EtoE", "enemy_basic");
            leftEnemy->takeDamage(static_cast<int>(dmg), nullptr, "splash", ctx);
        }
    }

    if(rightEnemy != nullptr && rightEnemy->isAlive()) {
        dmg = mDamageCalc.EnemyDamage(nullptr, this, ActType_4, -1, false, 0.0f, 0.0f, ctx);
        if(rightEnemy->isTargetable()) {   
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(rightEnemy), static_cast<int>(dmg), false, "EtoE", "enemy_basic");
            rightEnemy->takeDamage(0, nullptr, "splash", ctx);
        }
        else
        {
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(rightEnemy), static_cast<int>(dmg), false, "EtoE", "enemy_basic");
            rightEnemy->takeDamage(static_cast<int>(dmg), nullptr, "splash", ctx);
        }
    }

}
