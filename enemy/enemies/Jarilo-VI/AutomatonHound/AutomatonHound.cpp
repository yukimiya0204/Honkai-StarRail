#include "AutomatonHound.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

AutomatonHound::AutomatonHound()
{
    name = "AutomatonHound";
    id = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    status = CharacterJson::loadEnemyStatus(name);

    CharacterJson::loadEnemyWeakness(name, weakList,weakCount);
}

AutomatonHound::~AutomatonHound()
{
}

void AutomatonHound::act(){
    int selection = RandomGen::getRandomInt(VERTICALSTRIKE, SELEFHEALINGMODULE);
    printf("[AutomatonHound act] select = %d\n", selection);
    
    if(selection == VERTICALSTRIKE){
        AutomatonHound::VerticalStrike();
        
    }else if(selection == SELEFHEALINGMODULE){
        AutomatonHound::SelfHealingModule();
    }
} 

void AutomatonHound::VerticalStrike(){
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    float dmg = 0.0f;
    int idx = mDamageCalc.AggroTargetSelect(party);  
   
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->status.name.c_str());

    dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f);

    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), false, static_cast<int>(dmg), "EtoC", "enemy");
    target->takeDamage(static_cast<int>(dmg), id, enemy_id, ELEMENT_PHYSICAL);
    onAttack(*target, idx);
}

void AutomatonHound::SelfHealingModule(){
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();

    int heal = this->status.MaxHp * mTable.getHealRate();
    printf("[SelfHealingModule] 味方(敵)の全体ヒール\n");
    for(auto & enemy: enemies){
       BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(heal), "EtoE", "heal");
       enemy->status.CurrentHp += heal;
       Status_ClampHp(&(enemy->status));
    }
}
