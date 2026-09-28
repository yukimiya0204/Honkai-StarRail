#include <cstdio>
#include <ctime>


#include "Yanqing.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"




Yanqing::Yanqing()
{
    //Character基底クラスのメンバを設定
    
    name = "Yanqing";
    id   = JsonLoader::nameToId(name);
    printf("[Tingyun コンストラクタ]id : %d\n", id);
    element = ELEMENT_ICE;
    path = PATH_THEHUNT;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 2; //1~ 7
    SkillTrajectory = 4;//1~ 12
    UltTrajectory = 4;//1~ 12
    GiftTrajectory = 5;//1~ 12

    BasicAttackHitCount = 3;
    SkillHitCount = 4;
    FollowUpHitCount = 2; 

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

}

float Yanqing::BasicTrajectoryTable() const 
{
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Yanqing::SkillTrajectoryTable() const
{
    const float table[] = { 1.10f, 1.21f, 1.32f, 1.43f, 1.54f, 1.65f, 1.7875f, 1.925f, 2.0625f, 2.20f, 2.31f, 2.42f };
    return table[SkillTrajectory - 1];
}

float Yanqing::UltTrajectoryTable() const
{
    const float table[] = { 0.30f, 0.32f, 0.34f, 0.36f, 0.38f, 0.40f, 0.425f, 0.45f, 0.475f, 0.50f, 0.52f, 0.54f };
    return table[UltTrajectory - 1];
}

float Yanqing::UltCritDmgTrajctoryTable() const
{
    const float table[] = { 2.10f, 2.24f, 2.38f, 2.52f, 2.66f, 2.80f, 2.975f, 3.15f, 3.325f, 3.50f, 3.64f, 3.78f };
    return table[UltTrajectory - 1];
}
    
float Yanqing::GiftCritRateTrajectoryTable() const
{
    const float table[] = { 0.15f, 0.155f, 0.16f, 0.165f, 0.17f, 0.175f, 0.18125f, 0.1875f, 0.19375f, 0.20f, 0.205f, 0.21f };
    return table[GiftTrajectory - 1];
}   

float Yanqing::GiftCritDmgTrajectoryTable() const
{
    const float table[] = { 0.15f, 0.165f, 0.18f, 0.195f, 0.21f, 0.225f, 0.24375f, 0.2625f, 0.28125f, 0.30f, 0.315f, 0.33f };
    return table[GiftTrajectory - 1];
}

float Yanqing::GiftFixedRateTrajectoryTable() const
{
    const float table[] = { 0.50f, 0.51f, 0.52f, 0.53f, 0.54f, 0.55f, 0.5625f, 0.575f, 0.5875f, 0.60f, 0.61f, 0.62f };
    return table[GiftTrajectory - 1];
}

float Yanqing::GiftFollowUpTrajectoryTable() const
{
    const float table[] = { 0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40625f, 0.4375f, 0.46875f, 0.50f, 0.525f, 0.55f };
    return table[GiftTrajectory - 1];
}

float Yanqing::GiftAdditionalTrajectoryTable() const
{
    const float table[] = { 0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40625f, 0.4375f, 0.46875f, 0.50f, 0.525f, 0.55f };
    return table[GiftTrajectory - 1];
}


void Yanqing::applyGiftBuffBySkill()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = BUFFID_YANQING_SOULSTEEL_SYNC;
    buff.type = BUFF_DEBUFF_MAX; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0;
    buff.duration = 1; 
    buff.ableCount = -1;

    removeBuffByBuffId(BUFFID_YANQING_SOULSTEEL_SYNC);
    addBuff(buff);

}

void Yanqing::applyUltCritRateBuff()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_ULT_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = ultCritRate;
    buff.duration = 1; 
    buff.ableCount = -1;

    removeBuffByBuffId(BUFFID_YANQING_ULT_CRIT_RATE_UP);
    addBuff(buff);
}

void Yanqing::applyUltCritDmgBuff()
{
    if(this->isBuffActive(BUFFID_YANQING_ULT_CRIT_DMG_UP))
    {
        BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_ULT_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = UltCritDmgTrajctoryTable();
    buff.duration = 1; 
    buff.ableCount = -1;

    removeBuffByBuffId(BUFFID_YANQING_ULT_CRIT_DMG_UP);
    addBuff(buff);
    }
}

void Yanqing::applyGiftCritRateBuff()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_GIFT_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = GiftCritRateTrajectoryTable();
    buff.duration = 1; 
    buff.ableCount = -1;

    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP);
    addBuff(buff);
}

void Yanqing::applyGiftCritDmgBuff()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_GIFT_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = GiftCritDmgTrajectoryTable();
    buff.duration = 1; 
    buff.ableCount = -1;

    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP);
    addBuff(buff);
}

float Yanqing::applyGift(float currentDmg, Enemy& target, BattleContext& ctx)
{
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    
    if((roll < GiftFixedRateTrajectoryTable()))
    {
        currentDmg = applyGiftFollowUpAttack(currentDmg, target, ctx);
        if(RandomGen::getRandomFloat() < giftBaseRate)
        {

        }
            return currentDmg;
    }
    else
    {
        currentDmg = 0.0f;
        return currentDmg;
    }
}


float Yanqing::applyGiftFollowUpAttack(float currentDmg, Enemy& target, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    
    if(!(roll < GiftFixedRateTrajectoryTable())) return currentDmg;
    int select = ctx.getEnemyIndex(&target);
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float followTrajectory = 0.0f;
    bool isCrit = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onFollowUpAttack(this, ctx, targetEnemies);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i]->isSamePath)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onFollowUpAttack(targetEnemies, ctx, select);
        }
    }

    Damage d;
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total + currentDmg)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg), false,
            "CtoE",
            "followup_total"
        );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "followup_total", ctx);
    }
    else
    {
        for(int i = 0; i < FollowUpHitCount; ++i)
        {      
            switch(i)
            {
                case 0: {followTrajectory = GiftFollowUpTrajectoryTable() * 0.70f;  printf("followTrajectory0%.3f\n", followTrajectory); break;}
                case 1: {followTrajectory = GiftFollowUpTrajectoryTable() * 0.30f;  printf("followTrajectory1%.3f\n", followTrajectory); break;}
                default: break;
            }

            // 乱数生成の初期化
            float roll = RandomGen::getRandomFloat();
            isCrit = false;

            if(roll < status.CritRate)
            {
                isCrit = true;    
                if(isCritOnAttack == false) isCritOnAttack = true;
            }
            //ダメージ計算　変更
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.RealAtk, followTrajectory, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Ice_DMG_Boost, status.Follow_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Ice_RES, status.Ice_RES_PEN),
                d.DMGTaken_calc(status.Ice_DMG_Taken, status.Follow_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;


            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total + currentDmg)),
                target.status.MaxToughness, target.status.Toughness,
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "followup_total"
            );
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_ICE, id);
        }

    }

    //遺物の処理

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onFollowUpAttackEnd(this, ctx, targetEnemies);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onFollowUpAttackEnd(targetEnemies, ctx, select);
        }
    }
    return dmg_total;
}

void Yanqing::applyGiftFrozenDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_YANQING_GIFT_FROZEN;
    buff.type = DEBUFF_FROZEN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = GiftAdditionalTrajectoryTable();
    buff.duration = 1; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_YANQING_GIFT_FROZEN);
    target.addBuff(buff);
}

void Yanqing::resetBuffOnHit()
{
    removeBuffByBuffId(BUFFID_YANQING_SOULSTEEL_SYNC);
    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP);
    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP);
}

//いったん　デバック待ち
void Yanqing::applyAdditional1(Enemy& target, BattleContext& ctx)
{
    for(int i = 0; i < target.weakCount; ++i)
    {
        if(target.weakList[i] == ELEMENT_ICE)
        {
            break;
        }else if(i == target.weakCount--)
        {
            return;
        }
    }
    bool isCrit = false;
    float dmg = 0.0f;

    Damage d;
    if(!target.isTargetable())
    {
        //ログに記録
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
            "CtoE",
            "followup_total"
        );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg), this, "additiona;_total", ctx);
    }
    else
    {
        // 乱数生成の初期化
        float roll = RandomGen::getRandomFloat();
        isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
            if(isCritOnAttack == false) isCritOnAttack = true;
        }
        //ダメージ計算
        dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, additional1Rate, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Ice_DMG_Boost, status.Additional_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level, target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Ice_RES, status.Ice_RES_PEN),
            d.DMGTaken_calc(status.Ice_DMG_Taken, status.Additional_DMG_Taken),
            d.DMG_Mitigation_Multiplier(target.buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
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
            this->name, target.name, static_cast<int>(dmg), isCrit,
            "CtoE",
            "followup_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg), this, "additional_total", ctx);
    
    }

}

void Yanqing::applyAdditional2()
{
    BuffEntry buff = {};
     buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_ADDITIONAL2;
    buff.type = BUFF_EFFECT_RES_UP; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = GiftAdditionalTrajectoryTable();
    buff.duration = 1; 
    buff.ableCount = -1;

    //バフを適用
    addBuff(buff);
}

void Yanqing::applyAdditional3()
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_YANQING_ADDITIONAL3;
    buff.type = BUFF_SPD_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = GiftAdditionalTrajectoryTable();
    buff.duration = 1; 
    buff.ableCount = -1;

    //バフを適用
    addBuff(buff);
}

Yanqing::~Yanqing()
{
    //何もしない
}


void Yanqing::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float basicTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onBasicAttack(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, &target);
    }
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onBasicAttackStart(targetEnemies, ctx, select);
        }
    }

    //EPの追加
    gainEP(20.0f);

    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, target.status.CurrentHp,
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "basic_total"
        );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.50f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.25f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
                case 2: {basicTrajectry = BasicTrajectoryTable() * 0.25f;  printf("basicTrajectry2%.3f\n", basicTrajectry); break;}
                default: break;
            }
            // 乱数生成の初期化
            float roll = RandomGen::getRandomFloat();
            isCrit = false;

            if(roll < status.CritRate)
            {
                isCrit = true;    
                if(isCritOnAttack == false) isCritOnAttack = true;
            }
            //ダメージ計算　変更
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Ice_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Ice_RES, status.Ice_RES_PEN),
                d.DMGTaken_calc(status.Ice_DMG_Taken, status.Basic_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;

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
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "basic"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }
        //靭性削り 
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_ICE, id);
        }
        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "basic_total"
        );

        //追撃攻撃の処理
        dmg_total += applyGiftFollowUpAttack(dmg_total, target, ctx);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onBasicAttackEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onBasicAttackEnd(targetEnemies, ctx, select);
        }
    }
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }    
}


void Yanqing::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onSkill(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, &target);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onSkillStart(targetEnemies, ctx, select);
        }
    }

    //EPの追加　変更
    gainEP(30.0f);

    Damage d;
    printf("[%s] 戦闘スキル\n", name.c_str());

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, target.status.CurrentHp,
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "basic_total"
        );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++) 
        {
            switch(i)
            {
                case 0: {skillTrajectry = BasicTrajectoryTable() * 0.25f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = BasicTrajectoryTable() * 0.25f;  printf("skillTrajectry1%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = BasicTrajectoryTable() * 0.25f;  printf("skillTrajectry2%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry = BasicTrajectoryTable() * 0.25f;  printf("skillTrajectry3%.3f\n", skillTrajectry); break;}
                default: break;
            }
            // 乱数生成の初期化
            float roll = RandomGen::getRandomFloat();
            isCrit = false;

            if(roll < status.CritRate)
            {
                isCrit = true;    
                if(isCritOnAttack == false) isCritOnAttack = true;
            }
            //ダメージ計算 変更
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Ice_DMG_Boost, status.Skill_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Ice_RES, status.Ice_RES_PEN),
                d.DMGTaken_calc(status.Ice_DMG_Taken, status.Basic_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;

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
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "basic"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_ICE, id); //変更
        }
        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "basic_total"
        );

        //追撃攻撃の処理
        dmg_total += applyGiftFollowUpAttack(dmg_total, target, ctx);
        
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onSkillEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onSkillEnd(targetEnemies, ctx, select);
        }
    }
    applyGiftBuffBySkill();
    applyAdditional2();
    
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }    

}

void Yanqing::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onUltimate(this, ctx, targetEnemies);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onUltimateStart(targetEnemies, ctx, select);
        }
    }
    applyUltCritRateBuff();
    applyUltCritDmgBuff(); //isBuffActiveの中身を記述
    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);

    Damage d;
    printf("[%s] 奥義：\n", name.c_str());


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, target.status.CurrentHp,
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "ult_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    else
    {

        //乱数生成の初期化
        float roll = RandomGen::getRandomFloat();
        isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
            if(isCritOnAttack == false) isCritOnAttack = true;
        }

        //ダメージ計算 変更
        dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, UltTrajectoryTable(), d.BaseDmg_Additive_calc(this, ctx, &target, "ult")),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
            d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );

        dmg_total += dmg;
        
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 30.0f, ELEMENT_ICE, id);
        }

        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)), 
            target.status.MaxToughness, target.status.Toughness, 
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "ult_total"
        );
        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, &target);
        }

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    //遺物の処理    

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onUltimateEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onUltimateEnd(targetEnemies, ctx, select);
        }
    }
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
    
}

void Yanqing::onTurnStart(BattleContext& ctx)
{
    if(!isBuffActive(BUFFID_YANQING_SOULSTEEL_SYNC))
    {
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP); // 会心率
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP); // 会心ダメージ
        removeBuffByBuffId(BUFFID_YANQING_ADDITIONAL2); 
    }
}

void Yanqing::onTurnEnd(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    if(!isBuffActive(BUFFID_YANQING_SOULSTEEL_SYNC))
    {
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP); // 会心率
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP); // 会心ダメージ
        removeBuffByBuffId(BUFFID_YANQING_ADDITIONAL2); 
    }
}

void Yanqing::onHealStart(Character& target, BattleContext& ctx)
{
}

void Yanqing::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Yanqing::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Yanqing::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Yanqing::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Yanqing::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Yanqing::onTakeDamaged(Enemy& enemy, BattleContext& ctx, int select)
{
    //ダメージを受けたときにスキルのバフを解除する
    resetBuffOnHit();
}