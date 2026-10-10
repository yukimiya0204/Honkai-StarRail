//=====================
//WarArmer isnot available to control in this program with another enemy once.
//you come here again after .
//==================

#include "FuriaeArcher.h"
#include "..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\battle\BattleContext.h"


FuriaeArcher::FuriaeArcher(){
    name = "FuriaeArcher";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
    BuffEntry buff;
        buff.sourceId = this->id;
        buff.either   = BUFF;
        buff.duration = 3;
        buff.durationType = DURATION_TYPE_FOREVER;
        buff.stack = 3;
        buff.isChar = false;
        buff.isSkill = false;
        buff.isDoT = false;
        buff.value = 0.10f;
        buff.type = BUFF_DMG_MIGRATION_UP;
    buffs.push_back(buff);

    skillHit = 5;
    
}

FuriaeArcher::~FuriaeArcher() {}

void FuriaeArcher::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool check = false;
    int count = 0;

    for(int i = 0; i < party.size(); i++){

        dmg = mDamageCalc.EnemyDamage(party[i], this, ActType_1, skillHit, false, 0.0f, 0.0f, ctx);
        count++;
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(party[i]), false, static_cast<int>(dmg), "EtoC", "enemy_basic");
        party[i]->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
    }

    while(count < 5){
        
        int idx = mDamageCalc.AggroTargetSelect(party);
   
        Character* target = party[idx];

        printf("[%s] %s に攻撃！\n",
            name.c_str(), target->status.name.c_str());
        
        
        bool check = false;

        float dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, skillHit, false, 0.0f, 0.0f, ctx);
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), false, static_cast<int>(dmg), "EtoC", "enemy_basic");
        target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
        onAttack(*target, ctx, idx);

        count++;
    }
}