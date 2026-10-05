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

    Damage d;
    
    bool check = false;
    int count = 0;

    for(int i = 0; i < party.size(); i++){

        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.Atk, 1.0f, 0),
            d.DamageCalc_critMultiplier(check, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(party[i]->status.Level,
            status.Level, party[i]->status.RealDef, 0.0f, status.def_Ignore),
            //次は属性耐性係数から
            d.AttributeRes_calc(party[i]->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
            d.DMG_Mitigation_Multiplier(party[i]->buffs),
            0.9f,
            &party[i]->status
        );
        count++;
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            party[i]->status.MaxHp, math.sub(party[i]->status.CurrentHp, static_cast<int>(dmg)),
            party[i]->status.MaxToughness, party[i]->status.Toughness,
            party[i]->status.MaxEP, party[i]->status.CurrentEP,
            party[i]->status.MaxShield, party[i]->status.Shield,
            this->name, party[i]->name, static_cast<int>(dmg), false,
            "EtoC",
            "enemy_basic"
        );
        party[i]->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
        onAttack(*party[i], ctx, i);

        for(int i = 0; i < party.size(); i++){
            party[i]->onTakeDamaged(*this, ctx, i);
            if(party[i]->isSamePath){
                party[i]->lightCone->onHit(ctx, this);   // ← LightConeに追加
            }
        }
    }

    while(count < 5){
        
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
}