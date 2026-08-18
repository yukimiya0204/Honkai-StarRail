//=====================
//WarArmer isnot available to control in this program with another enemy once.
//you come here again after .
//==================

#include "Test.h"
#include "../../character/Character.h"
#include "../../battle/BattleLog.h"
#include "../../battle/DamageCalc.h"
#include "../../loader/jsonloader/CharacterJson.h"
#include "../../battle/BattleContext.h"


Test::Test(){
    name = "Test";
    id   = EnemyLoader::nameToId(name);
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
}

Test::~Test() {}

void Test::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();

    srand((unsigned int) time(NULL));
    int idx = rand() % ctx.getParty().size();
    Character* target = party[idx];

    int dmg = 10;

    BattleLog::addDamage(this->name, target->name, dmg, false,
        target->status.MaxHp, math.sub(target->status.CurrentHp, dmg), target->status.MaxToughness,
        target->status.Toughness, status.MaxEP, status.CurrentEP, "basic");
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
    

    return; 
}