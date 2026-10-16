#include "AutomatonHound.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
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

void AutomatonHound::act(BattleContext& ctx){
    srand((unsigned int) time(NULL));
    int selection = rand() % AUTOMATONHOUND_MAX;
    printf("[AutomatonHound act] select = %d\n", selection);
    
    if(selection == VERTICALSTRIKE){
        AutomatonHound::VerticalStrike(ctx);
        
    }else if(selection == SELEFHEALINGMODULE){
        AutomatonHound::SelfHealingModule(ctx);
    }
} 

void AutomatonHound::VerticalStrike(BattleContext& ctx){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg = 0.0f;
    int idx = mDamageCalc.AggroTargetSelect(party);  
   
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->status.name.c_str());

    dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f, ctx);

    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), false, static_cast<int>(dmg), "EtoC", "enemy_basic");
    target->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    onAttack(*target, ctx, idx);
}

void AutomatonHound::SelfHealingModule(BattleContext& ctx){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    int heal = this->status.MaxHp * mTable.getHealRate();
    printf("[SelfHealingModule] 味方(敵)の全体ヒール\n");
    for(auto & enemy: enemies){
       BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(enemy), static_cast<int>(heal), false, "EtoE", "heal");
       enemy->status.CurrentHp += heal;
       Status_ClampHp(&(enemy->status));
    }
}

