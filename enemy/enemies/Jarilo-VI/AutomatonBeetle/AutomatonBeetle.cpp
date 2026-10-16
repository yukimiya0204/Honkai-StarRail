#include <random>

#include "AutomatonBeetle.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"


AutomatonBeetle::AutomatonBeetle(){
    name = "AutomatonBeetle";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    HaveShield = false;
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
}

AutomatonBeetle::~AutomatonBeetle() {}

void AutomatonBeetle::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg = 0.0f;

    int idx = mDamageCalc.AggroTargetSelect(party);  
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->status.name.c_str());

    dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f, ctx);
    printf("[%s] 与ダメージ : %d\n", name.c_str(), static_cast<int>(dmg));
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), static_cast<int>(dmg), false, "EtoC", "enemy_basic");
    printf("[%s] 攻撃: %s に %d ダメージ\n", name.c_str(), target->status.name.c_str(), static_cast<int>(dmg));
    
    if(!HaveShield){
        printf("[%s] シールドなし -> バリア付与\n", name.c_str());
        HaveShield = true;
        canBeTakenDamage = false;
    }

    target->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    onAttack(*target, ctx, idx);
}


 //=======ダメージ・回復=======
void AutomatonBeetle::takeDamage(int dmg, Character* source,
    std::string type, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

        printf("[finalDmg]受け取り : %d\n", dmg);
        if(dmg < 0) dmg = 0;
        
        if(HaveShield){
            printf("[AutomatonBeetle]シールドをはがした\n");
            HaveShield = false;
            return;
        }

        onTakeDamage(*source, ctx);
        status.CurrentHp -= dmg;
        Status_ClampHp(&status);
        printf("current hp : %d\n", status.CurrentHp);
        if(status.CurrentHp == 0){
            IfKilledEnemy(ctx);
            for(Character* c : party)
            {
                c->onEnemyKilled(*this, ctx, 0);
            }

        }

        printf("[%s] %dダメージ -> HP %d / %d\n", 
            name.c_str(), dmg,
        status.CurrentHp, status.MaxHp);
}

void AutomatonBeetle::checkTargetable(BattleContext& ctx) 
{
    if(HaveShield){
        canBeTakenDamage = false;
    }
    else
    {
        canBeTakenDamage = true;
    }
}