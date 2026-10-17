#include "SilvermaneSoldier.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

SilvermaneSoldier::SilvermaneSoldier(){
    name = "SilvermaneSoldier";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
}

SilvermaneSoldier::~SilvermaneSoldier() {}

void SilvermaneSoldier::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    int idx = mDamageCalc.AggroTargetSelect(party);  
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->status.name.c_str());

    float dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f, ctx);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&target), false, static_cast<int>(dmg), "EtoC", "enemy_basic");
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);

    TirelessCharge(*target, ctx);
}


void SilvermaneSoldier::TirelessCharge(Character& c, BattleContext& ctx) {
    
    float realchance = mDamageCalc.DebuffHitRate_calc(mTable.getBaseRate(), status.EffectHit, c.status.EffectRes, 0.0f);
    srand((unsigned int) time(NULL));
    float roll = (float)rand()/(float)RAND_MAX;

    if(roll <= realchance){
        BuffEntry buff;
            buff.sourceId   = this->id;
            buff.uniqueId   = enemy_id;
            buff.either     = DEBUFF;
            buff.buffId     = DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN;
            buff.type       = DEBUFF_DEF_DOWN;
            buff.isSkill    = true;
            buff.isChar     = false;
            buff.isDoT  = false;
            buff.value      = mTable.getDefDownRate();
            buff.duration   = 2;
            buff.stack      = 0;
            buff.durationType = DURATION_TYPE_TURN;
  
        c.removeBuffByBuffId(buff.buffId);
        c.addBuff(buff);
    }
}