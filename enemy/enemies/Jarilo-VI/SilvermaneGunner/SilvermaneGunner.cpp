#include "SilvermaneGunner.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

SilvermaneGunner::SilvermaneGunner(){
    name = "SilvermaneGunner";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
}

SilvermaneGunner::~SilvermaneGunner() {}

void SilvermaneGunner::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    int idx = mDamageCalc.AggroTargetSelect(party);  
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->status.name.c_str());

    float dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f, ctx);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&target), false, static_cast<int>(dmg), "EtoC", "Piercing_Grenade");
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
    Piercing_Grenade(*target, ctx);
}

void SilvermaneGunner::Piercing_Grenade(Character& c, BattleContext& ctx){
    float realchance = mDamageCalc.DebuffHitRate_calc(mTable.getBaseRate(), status.EffectHit, c.status.EffectRes, c.status.BleedRes);
    float roll = RandomGen::getRandomFloat();

    if(roll <= realchance){
        BuffEntry buff;
            buff.sourceId   = this->id;
            buff.uniqueId   = enemy_id;
            buff.either     = DEBUFF;
            buff.buffId     = DEBUFFID_SILVERMANEGUNNER_BLEED;
            buff.type       = BUFF_DEBUFF_MAX;
            buff.isChar     = false;
            buff.isSkill    = true;
            buff.isDoT  = false;
            buff.value      = mTable.getBleedRate();
            buff.duration   = 2;
            buff.stack      = 0;
            buff.durationType = DURATION_TYPE_TURN;

        c.removeBuffByBuffId(buff.buffId);
        c.addBuff(buff);
        printf("[Piercing_Grenade]追加した\n");
    }
}


