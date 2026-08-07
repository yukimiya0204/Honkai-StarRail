//=====================
//WarArmer isnot available to control in this program with another enemy once.
//you come here again after .
//==================

#include "Test.h"
#include "../../character/Character.h"
#include "../../battle/BattleLog.h"
#include "../../battle/DamageCalc.h"
#include "../../loader/jsonloader/CharacterJson.h"


Test::Test(){
    name = "Test";
    id   = EnemyLoader::nameToId(name);
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
}

Test::~Test() {}

void Test::act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) {
    return; 
}