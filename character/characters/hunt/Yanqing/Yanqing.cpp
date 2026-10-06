#include <cstdio>
#include <ctime>


#include "Yanqing.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"




Yanqing::Yanqing()
{
    //Character基底クラスのメンバを設定
    
    status.name = "Yanqing";
    id   = JsonLoader::nameToId(status.name);
    printf("[Tingyun コンストラクタ]id : %d\n", id);
    element = ELEMENT_ICE;
    path = PATH_THEHUNT;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    BasicAttackHitCount = 3;
    SkillHitCount = 4;
    FollowUpHitCount = 2; 

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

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
    buff.value = mTable.Yanqing_GiftCritRateTrajectoryTable.Get();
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
    buff.value = mTable.Yanqing_GiftCritDmgTrajectoryTable.Get();
    buff.duration = 1; 
    buff.ableCount = -1;

    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP);
    addBuff(buff);
}

float Yanqing::applyGift(float currentDmg, Enemy& target, BattleContext& ctx)
{
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    
    if((roll < mTable.Yanqing_GiftFixedRateTrajectoryTable.Get()))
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
    Damage d;
    std::vector<Character*>& party = ctx.getParty();
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    
    if(!(roll < mTable.Yanqing_GiftFixedRateTrajectoryTable.Get())) return currentDmg;
    int select = ctx.getEnemyIndex(&target);
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float followTrajectory = 0.0f;
    bool isCrit = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstFollowUpAttackLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i]->isSamePath)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onFollowUpAttack(targetEnemies, ctx, select);
        }
    }


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "followup_total" );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "followup_total", ctx);
    }
    else
    {
        for(int i = 0; i < FollowUpHitCount; ++i)
        {      
            switch(i)
            {
                case 0: {followTrajectory = mTable.Yanqing_GiftFollowUpTrajectoryTable.Get() * 0.70f;  printf("followTrajectory0%.3f\n", followTrajectory); break;}
                case 1: {followTrajectory = mTable.Yanqing_GiftFollowUpTrajectoryTable.Get() * 0.30f;  printf("followTrajectory1%.3f\n", followTrajectory); break;}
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


            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "followup_total" );

            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_ICE, id);
        }

    }

    //遺物の処理

    //光円錐の処理
    lightCone->onLastFollowUpAttackLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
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
    buff.value = mTable.Yanqing_GiftAdditionalTrajectoryTable.Get();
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
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "followup_total" );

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
        


        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "followup_total" );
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
    buff.value = mTable.Yanqing_GiftAdditionalTrajectoryTable.Get();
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
    buff.value = mTable.Yanqing_GiftAdditionalTrajectoryTable.Get();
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
    Damage d;
    printf("[%s] 通常攻撃\n", status.name.c_str());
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
    lightCone->onFirstBasicLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = mTable.Yanqing_BasicTrajectoryTable.Get() * 0.50f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = mTable.Yanqing_BasicTrajectoryTable.Get() * 0.25f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
                case 2: {basicTrajectry = mTable.Yanqing_BasicTrajectoryTable.Get() * 0.25f;  printf("basicTrajectry2%.3f\n", basicTrajectry); break;}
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

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り 
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_ICE, id);
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        //追撃攻撃の処理
        dmg_total += applyGiftFollowUpAttack(dmg_total, target, ctx);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightCone->onLastBasicLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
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
    Damage d;
    printf("[%s] 戦闘スキル\n", status.name.c_str());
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
    lightCone->onFirstSkillLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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

    

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++) 
        {
            switch(i)
            {
                case 0: {skillTrajectry = mTable.Yanqing_BasicTrajectoryTable.Get() * 0.25f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = mTable.Yanqing_BasicTrajectoryTable.Get() * 0.25f;  printf("skillTrajectry1%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = mTable.Yanqing_BasicTrajectoryTable.Get() * 0.25f;  printf("skillTrajectry2%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry = mTable.Yanqing_BasicTrajectoryTable.Get() * 0.25f;  printf("skillTrajectry3%.3f\n", skillTrajectry); break;}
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

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_ICE, id); //変更
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        //追撃攻撃の処理
        dmg_total += applyGiftFollowUpAttack(dmg_total, target, ctx);
        
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightCone->onLastSkillLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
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

void Yanqing::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Yanqing::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] 奥義：\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    //遺物の処理
    //光円錐の処理
    lightCone->onFirstUltimateLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "ult_total" );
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
            d.BaseDmg_calc(status.RealAtk, mTable.Yanqing_UltTrajectoryTable.Get(), d.BaseDmg_Additive_calc(this, ctx, &target, "ult")),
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
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "ult_total" );
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    //遺物の処理    

    //光円錐の処理
    lightCone->onLastUltimateLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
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

void Yanqing::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Yanqing::onBattleStart(BattleContext& ctx)
{
}

void Yanqing::onAlive(BattleContext& ctx)
{
}

void Yanqing::onDead(BattleContext& ctx)
{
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

void Yanqing::onMyTurnStart(BattleContext& ctx)
{
}

void Yanqing::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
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

void Yanqing::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Yanqing::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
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
void Yanqing::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Yanqing::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
}

