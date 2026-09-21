#include "SilvermaneCannoneer.h"
#include "../../../common/EnemyIdGenerator.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleLog.h"
#include "../../../battle/DamageCalc.h"
#include "../../../loader/jsonloader/CharacterJson.h"
#include "../../../battle/BattleContext.h"

SilvermaneCannoneer::SilvermaneCannoneer(){
    name = "SilvermaneCannoneer";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
}

SilvermaneCannoneer::~SilvermaneCannoneer() {}

void SilvermaneCannoneer::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    srand((unsigned int) time(NULL));
    int select = rand() % SILVERMANECANNONEER_MAX;

    if(select == BARRAGE){ 
        Barrage(ctx);
    }else if(select == COVERINGSUPPORT){
        srand((unsigned int) time(NULL));
        int idx = rand() % enemies.size();
        CoveringSupport(ctx, idx);

    }    

}

void SilvermaneCannoneer::Barrage(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    Damage d;
    int idx = d.AggroTargetSelect(party);  
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->name.c_str());

    bool check = false;
  

    float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 1.3f, 0),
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

    for(int i = 0; i < party.size(); i++){
        party[i]->onTakeDamaged(*this, ctx, i);
        if(party[i]->isSamePath){
            party[i]->lightCone->onHit(party[i], ctx, this);   // ← LightConeに追加
        }
    }
    
    if(idx - 1 >= 0){
        Character* leftTarget = party[idx - 1];
        printf("[%s]に攻撃！\n", leftTarget->name.c_str());

        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.Atk, 1.0f, 0),
            d.DamageCalc_critMultiplier(check, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(leftTarget->status.Level,
            status.Level, leftTarget->status.RealDef, 0.0f, status.def_Ignore),
            //次は属性耐性係数から
            d.AttributeRes_calc(leftTarget->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
            d.DMG_Mitigation_Multiplier(leftTarget->buffs),
            0.9f,
            &leftTarget->status
        );

        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            leftTarget->status.MaxHp, math.sub(leftTarget->status.CurrentHp, static_cast<int>(dmg)),
            leftTarget->status.MaxToughness, leftTarget->status.Toughness,
            leftTarget->status.MaxEP, leftTarget->status.CurrentEP,
            leftTarget->status.MaxShield, leftTarget->status.Shield,
            this->name, leftTarget->name, static_cast<int>(dmg), false,
            "EtoC",
            "enemy_basic"
        );
        leftTarget->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);

        for(int i = 0; i < party.size(); i++){
            party[i]->onTakeDamaged(*this, ctx, i);
            if(party[i]->isSamePath){
                party[i]->lightCone->onHit(party[i], ctx, this);   // ← LightConeに追加
            }
        }
    }

    if(idx + 1 < (int)party.size()){
        Character* rightTarget = party[idx + 1];
        printf("[%s]に攻撃！\n", rightTarget->name.c_str());

        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.Atk, 1.0f, 0),
            d.DamageCalc_critMultiplier(check, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(rightTarget->status.Level,
            status.Level, rightTarget->status.RealDef, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(rightTarget->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
            d.DMG_Mitigation_Multiplier(rightTarget->buffs),
            0.9f,
            &rightTarget->status
        );

        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            rightTarget->status.MaxHp, math.sub(rightTarget->status.CurrentHp, static_cast<int>(dmg)),
            rightTarget->status.MaxToughness, rightTarget->status.Toughness,
            rightTarget->status.MaxEP, rightTarget->status.CurrentEP,
            rightTarget->status.MaxShield, rightTarget->status.Shield,
            this->name, rightTarget->name, static_cast<int>(dmg), false,
            "EtoC",
            "enemy_basic"
        );
        rightTarget->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);

        for(int i = 0; i < party.size(); i++){
            party[i]->onTakeDamaged(*this, ctx, i);
            if(party[i]->isSamePath){
                party[i]->lightCone->onHit(party[i], ctx, this);   // ← LightConeに追加
            }
        }
    }
}

void SilvermaneCannoneer::CoveringSupport(BattleContext& ctx, int idx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    Enemy* target = enemies[idx];

    printf("[%s] %s にカバーリングサポート！\n",
        name.c_str(), target->name.c_str());

    // カバーリングサポートの効果を適用する処理をここに追加
    BuffEntry buff;
    buff.sourceId   = this->id;
    buff.uniqueId   = enemy_id;
    buff.either     = BUFF;
    buff.buffId     = BUFFID_SILVERMANECANNONEER_SUPPORT;
    buff.type       = BUFF_DEBUFF_MAX;
    buff.isChar     = false;
    buff.isSkill    = true;
    buff.isSustain  = false;
    buff.value      = 0.0f; 
    buff.duration   = -1; 
    buff.stack      = 0;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    target->removeBuffByBuffId(buff.buffId);
    target->addBuff(buff);
}

void SilvermaneCannoneer::followUp(Character& target, BattleContext& ctx, int select) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    Damage d;
   
    int dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 2.2f, 0),
        d.DamageCalc_critMultiplier(false, status.CritDmg),
        d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target.status.Level,
        status.Level, target.status.RealDef, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(target.status.Physical_RES, status.Physical_RES_PEN),
        d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
        d.DMG_Mitigation_Multiplier(target.buffs),
        0.9f,
        &target.status
    );

    BattleLog::addDamage
    (
        status.MaxHp, status.CurrentHp,
        status.MaxToughness, status.Toughness,
        status.MaxEP, status.CurrentEP,
        status.MaxShield, status.Shield,
        target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg)),
        target.status.MaxToughness, target.status.Toughness,
        target.status.MaxEP, target.status.CurrentEP,
        target.status.MaxShield, target.status.Shield,
        this->name, target.name, static_cast<int>(dmg), false,
        "EtoC",
        "enemy_basic"
    );
    target.takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);

    for(int i = 0; i < party.size(); i++){
        party[i]->onTakeDamaged(*this, ctx, i);
        if(party[i]->isSamePath){
            party[i]->lightCone->onHit(party[i], ctx, this);   // ← LightConeに追加
        }
    }

    if(select - 1 >= 0){
        Character* leftTarget = party[select - 1];
        printf("[%s]に攻撃！\n", leftTarget->name.c_str());

        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.Atk, 1.5f, 0),
            d.DamageCalc_critMultiplier(false, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(leftTarget->status.Level,
            status.Level, leftTarget->status.RealDef, 0.0f, status.def_Ignore),
            //次は属性耐性係数から
            d.AttributeRes_calc(leftTarget->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
            d.DMG_Mitigation_Multiplier(leftTarget->buffs),
            0.9f,
            &leftTarget->status
        );

        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            leftTarget->status.MaxHp, math.sub(leftTarget->status.CurrentHp, static_cast<int>(dmg)),
            leftTarget->status.MaxToughness, leftTarget->status.Toughness,
            leftTarget->status.MaxEP, leftTarget->status.CurrentEP,
            leftTarget->status.MaxShield, leftTarget->status.Shield,
            this->name, leftTarget->name, static_cast<int>(dmg), false,
            "EtoC",
            "enemy_basic"
        );
        leftTarget->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);

        for(int i = 0; i < party.size(); i++){
            party[i]->onTakeDamaged(*this, ctx, i);
            if(party[i]->isSamePath){
                party[i]->lightCone->onHit(party[i], ctx, this);   // ← LightConeに追加
            }
        }
    }

    if(select + 1 < (int)party.size()){
        Character* rightTarget = party[select + 1];
        printf("[%s]に攻撃！\n", rightTarget->name.c_str());

        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.Atk, 1.5f, 0),
            d.DamageCalc_critMultiplier(false, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(rightTarget->status.Level,
            status.Level, rightTarget->status.RealDef, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(rightTarget->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
            d.DMG_Mitigation_Multiplier(rightTarget->buffs),
            0.9f,
            &rightTarget->status
        );

        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            rightTarget->status.MaxHp, math.sub(rightTarget->status.CurrentHp, static_cast<int>(dmg)),
            rightTarget->status.MaxToughness, rightTarget->status.Toughness,
            rightTarget->status.MaxEP, rightTarget->status.CurrentEP,
            rightTarget->status.MaxShield, rightTarget->status.Shield,
            this->name, rightTarget->name, static_cast<int>(dmg), false,
            "EtoC",
            "enemy_basic"
        );
        rightTarget->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);

        for(int i = 0; i < party.size(); i++){
            party[i]->onTakeDamaged(*this, ctx, i);
            if(party[i]->isSamePath){
                party[i]->lightCone->onHit(party[i], ctx, this);   // ← LightConeに追加
            }
        }
    }
    
}