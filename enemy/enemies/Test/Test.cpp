//=====================
//WarArmer isnot available to control in this program with another enemy once.
//you come here again after .
//==================

#include "Test.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\common\EnemyIdGenerator.h"


Test::Test(){
    name = "Test";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
}

Test::~Test() {}

void Test::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();

    srand((unsigned int) time(NULL));
    int idx = rand() % party.size();
    Character* target = party[idx];

    int dmg = 10;

    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), false, static_cast<int>(dmg), "EtoC", "basic");
    printf("靭性 : %f / %f\n", status.Toughness, status.MaxToughness);
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
    

    return; 
}