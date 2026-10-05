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

    Damage d;
    int idx = d.AggroTargetSelect(party);  
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->name.c_str());

    bool check = false;

     float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 3.0f, 0),
        d.DamageCalc_critMultiplier(check, status.CritDmg),
        d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target->status.Level,
        status.Level, target->status.RealDef, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(target->status.Physical_RES, status.Physical_RES_PEN),
        d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
        d.DMG_Mitigation_Multiplier(target->buffs),
        0.9f,
        &target->status
    );
    
    Piercing_Grenade(*target, ctx);

    BattleLog::addDamage
    (
        status.MaxHp, status.CurrentHp,
        status.MaxToughness, status.Toughness,
        status.MaxEP, status.CurrentEP,
        status.MaxShield, status.Shield,
        target->status.MaxHp, math.sub(target->status.CurrentHp, static_cast<int>(dmg)),
        target->status.MaxToughness, target->status.Toughness,
        target->status.MaxEP, target->status.CurrentEP,
        target->status.MaxShield, target->status.Shield,
        this->name, target->name, static_cast<int>(dmg), false,
        "EtoC",
        "enemy_basic"
    );
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
    onAttack(*target, ctx, idx);

    for(int i = 0; i < party.size(); i++){
        party[i]->onTakeDamaged(*this, ctx, i);
        if(party[i]->isSamePath){
            party[i]->lightCone->onHit(ctx, this);   // ← LightConeに追加
        }
    }

}

void SilvermaneGunner::Piercing_Grenade(Character& c, BattleContext& ctx){
    float realchance = CalcRealChance(1.0f, status.EffectHit, c.status.EffectRes, c.status.BleedRes);
    srand((unsigned int) time(NULL));
    float roll = (float)rand()/(float)RAND_MAX;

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
            buff.value      = 0.15f;
            buff.duration   = 2;
            buff.stack      = 0;
            buff.durationType = DURATION_TYPE_TURN;

        c.removeBuffByBuffId(buff.buffId);
        c.addBuff(buff);
        printf("[Piercing_Grenade]追加した\n");
    }
}


