#include <cstdio>
#include <ctime>

#include "Welt.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\damage\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\ActionPoints.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"



Welt::Welt()
{
    //Character基底クラスのメンバを設定
    status.name = "Welt";
    id   = JsonLoader::nameToId(status.name);
    element = ELEMENT_IMAGINARY;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    
    BasicAttackHitCount = 1;
    SkillHitCount = 4;
    UltHitCount = 2;


    Additional3EffectHitLimit = 40.0f;
    Additional3AtkBoost = 0.20f;
    Additional3MaxStack = 4;
    Additional3OverFlowStep = 10.0f;

    ultBaseHitRate = 50.0f;
    ultWeightlessRateByAttack = 0.04f;
    additional1DmgBoost = 0.10f;
    additional1MaxStack = 10;

}

void Welt::applySkillSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_SKILL_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; // ウルトの行動遅延デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f;
    buff.duration = 2; // ウルトの行動遅延のターン数を設定
    target.removeBuffByBuffId(DEBUFFID_WELT_SKILL_SPD_DOWN);
    target.addBuff(buff);
}

void Welt::applyImprisonedDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_IMPRISONED;
    buff.type = DEBUFF_IMPRISMONMENT;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = 0;
    buff.duration = 1; // 封印のターン数を設定
    target.removeBuffByBuffId(DEBUFFID_WELT_IMPRISONED);
    target.addBuff(buff);
}

void Welt::applyUltSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_ULT_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; // ウルトの行動遅延デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f;
    buff.duration = 1; // ウルトの行動遅延のターン数を設定
    target.removeBuffByBuffId(DEBUFFID_WELT_ULT_SPD_DOWN);
    target.addBuff(buff);
}

void Welt::applyUltActionPointDebuff(Enemy& target, BattleContext& ctx)
{
    ActionPoints& ap = ctx.getActionPoints();
    TurnUnit* unit = ap.getSearchUnit(&target);
    if(unit)
    {
        ap.ActionPoints_minus_percent(unit, mTable.Welt_UltActionPointDownTrajectoryTable.Get());
    }
}

void Welt::applyUltWeightlessDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_ULT_WEIGHTLESS;
    buff.type = BUFF_DEBUFF_MAX; // ウルトの無重力デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0;
    buff.duration = 2; // ウルトの無重力のターン数を設定
    buff.ableCount = 8;
    target.removeBuffByBuffId(DEBUFFID_WELT_ULT_WEIGHTLESS);
    target.addBuff(buff);
}
void Welt::applyGiftWeightlessSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_GIFT_WEIGHTLESS_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; // ウルトの無重力行動遅延デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.05f;
    buff.duration = 2; // ウルトの無重力行動遅延のターン数を設定
    target.removeBuffByBuffId(DEBUFFID_WELT_GIFT_WEIGHTLESS_SPD_DOWN);
    target.addBuff(buff);
}

void Welt::applyGiftWeightlessDefDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_GIFT_WEIGHTLESS_DEF_DOWN;
    buff.type = DEBUFF_DEF_DOWN; // ウルトの無重力防御低下デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.40f;
    buff.duration = 2; // ウルトの無重力防御低下のターン数を設定
    target.removeBuffByBuffId(DEBUFFID_WELT_GIFT_WEIGHTLESS_DEF_DOWN);
    target.addBuff(buff);
}

float Welt::applyGiftWeightlessAdditionalDmg_calc(Enemy& target, BattleContext& ctx, float currentDmg)
{
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;

    if(!target.isTargetable())
    {
        //ロブに追加
        BattleLog::addDamage(
            static_cast<void*>(this), static_cast<void*>(&target), false,
            static_cast<int>(dmg_total),
            "CtoE",
            "additional_total"
        );
        return dmg_total;
    }
    else
    {

        // 乱数生成 of 初期化
        isCrit = isCritical();
        // ダメージ計算
        dmg = mDamageCalc.Damage(this, &target, Additional1, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;
        // ログに追加
        BattleLog::addDamage(
            static_cast<void*>(this), static_cast<void*>(&target), isCrit,
            static_cast<int>(dmg_total),
            "CtoE",
            "additional_total"
        );
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit, id);
        return dmg_total;
    }
}

void Welt::applyAdditional1GainEp(BattleContext& ctx)
{
    gainEP(30.0f);
}

float Welt::applyAdditional2AdditionalDmg(Enemy& target, BattleContext& ctx, std::string trajectoryType, float currentDmg)
{
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float Additional2Trajectory = 0.0f;
    bool isCrit = false;

    if(!target.isTargetable())
    {
        //ロブに追加
        BattleLog::addDamage(
            static_cast<void*>(this), static_cast<void*>(&target), false,
            static_cast<int>(dmg_total),
            "CtoE",
            "additional_total"
        );
        return dmg_total;
    }
    else
    {
        // 乱数生成 of 初期化
        isCrit = isCritical();
        // ダメージ計算
        if(trajectoryType == "basic")
        {
            dmg = mDamageCalc.Damage(this, &target, Additional2, -1, isCrit, 0.0f, 0.0f, ctx);
        }
        else if(trajectoryType == "skill")
        {
            dmg = mDamageCalc.Damage(this, &target, Additional3, -1, isCrit, 0.0f, 0.0f, ctx);
        }
        dmg_total += dmg;

        // ログに追加
        BattleLog::addDamage(
            static_cast<void*>(this), static_cast<void*>(&target), isCrit,
            static_cast<int>(dmg_total),
            "CtoE",
            "additional_total"
        );
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit, id);
        return dmg_total;
    }
}

void Welt::applyAdditional3(BattleContext& ctx)
{
    if(status.EffectHit >= Additional3EffectHitLimit)
    {
        float changeEffectHitToAtk = status.EffectHit - Additional3EffectHitLimit;
        applyAdditional3Effect(changeEffectHitToAtk, ctx);
    }
}

void Welt::applyAdditional3Effect(float changeEffectHitToAtk, BattleContext& ctx)
{
    //ADDITIONAL3が適用されていなければ
    if(!isBuffActive(BUFFID_WELT_ADDITIONAL3) && changeEffectHitToAtk >= Additional3OverFlowStep)
    {
        int buffStack = changeEffectHitToAtk / Additional3OverFlowStep;
        if(buffStack > Additional3MaxStack) buffStack = Additional3MaxStack;

        BuffEntry buff;
        buff.sourceId = id; 
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_WELT_ADDITIONAL3;
        buff.type = BUFF_ATK_UP;
        buff.isOwnBuff = true;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.value = Additional3AtkBoost * buffStack;
        buff.duration = -1; 
        buff.stack = buffStack;
        buff.durationType = DURATION_TYPE_FOREVER;
        addBuff(buff);
    }
    else
    {
        BuffEntry& buff = getBuff(BUFFID_WELT_ADDITIONAL3);
        removeBuffEffect(buff);
        int buffStack = changeEffectHitToAtk / Additional3OverFlowStep;
        if(buffStack <= 0)
        {
            removeBuffByBuffId(BUFFID_WELT_ADDITIONAL3);
        }
        else
        {
            if(buffStack > Additional3MaxStack) buffStack = Additional3MaxStack;
            buff.value = Additional3AtkBoost * buffStack;
            buff.stack = buffStack;
            applyBuffEffect(buff);
        }
    }
}

void Welt::applyAdditional3GainEp(Enemy& target, BattleContext& ctx)
{
    gainEP(5.0f); // 追加能力3のEP獲得処理
}

Welt::~Welt()
{
    //何もしない
}

void Welt::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 通常攻撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstBasicLightCone(ctx, targetEnemies, select, id);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
    //EPの追加
    gainEP(20.0f);


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            static_cast<void*>(this), static_cast<void*>(&target), false,
            static_cast<int>(dmg_total),
            "CtoE",
            "basic_total"
        );
        //付加ダメージの処理
        dmg_total += applyAdditional2AdditionalDmg(target, ctx, "basic", dmg_total);
        if(target.isDebuffActive(DEBUFF_SPD_DOWN))
        {
            dmg_total += applyGiftWeightlessAdditionalDmg_calc(target, ctx, dmg_total);
        }
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        // 乱数生成 of 初期化
        isCrit = isCritical();

        //ダメージ計算
        dmg = mDamageCalc.Damage(this, &target, Basic, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;

        //靭性削り
        reductionToughness(target, 10.0f, ELEMENT_IMAGINARY, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit, id);

        //付加ダメージの処理
        dmg_total += applyAdditional2AdditionalDmg(target, ctx, "basic", dmg_total);
        if(target.isDebuffActive(DEBUFF_SPD_DOWN))
        {
            dmg_total += applyGiftWeightlessAdditionalDmg_calc(target, ctx, dmg_total);
        }
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastBasicLightCone(ctx, targetEnemies, select, id);
    lightCone->onLastInspectEnemyLightCone(ctx, &target, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Welt::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] スキル\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    float skillTrajectry = 0.0f;
    skillTrajectry = mTable.Welt_SkillTrajectoryTable.Get();
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstSkillLightCone(ctx, targetEnemies, select, id);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    //EPの追加
    gainEP(30.0f);


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //付加ダメージの処理
        dmg_total += applyAdditional2AdditionalDmg(target, ctx, "skill", dmg_total);
        if(target.isDebuffActive(DEBUFF_SPD_DOWN))
        {
            dmg_total += applyGiftWeightlessAdditionalDmg_calc(target, ctx, dmg_total);
        }
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        // 乱数生成の初期化
        isCrit = isCritical();
        //ダメージ計算
        dmg = mDamageCalc.Damage(this, &target, Skill, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;

        //靭性削り
        reductionToughness(target, 10.0f, ELEMENT_IMAGINARY, ctx);

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );

        lightCone->onCriticalHitLightCone(ctx, &target, isCrit, id);
        //付加ダメージの処理
        dmg_total += applyAdditional2AdditionalDmg(target, ctx, "skill", dmg_total);
        if(target.isDebuffActive(DEBUFF_SPD_DOWN))
        {
            dmg_total += applyGiftWeightlessAdditionalDmg_calc(target, ctx, dmg_total);
        }
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    //最初に狙った敵だけに対しての処理
    //遺物の処理
    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target, id);
    //キャラの処理
    float roll = RandomGen::getRandomFloat();
    bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(mTable.Welt_SkillSpdDownTrajectoryTable.Get(), status.EffectHit, target.status.EffectRes, 0.0f));
    if(isDebuffHit)
    {
        applySkillSpdDownDebuff(target, ctx);
    }


    for(int i = 0; i < SkillHitCount; i++)
    {
        dmg_personal = 0.0f;
        // 乱数生成の初期化
        int idx = RandomGen::getRandomInt(0, enemies.size() - 1);
        Enemy* randomTarget = enemies[idx];
        targetEnemies.push_back(randomTarget);

        lightCone->onFirstInspectEnemyLightCone(ctx, randomTarget, id);
        if(!randomTarget->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(randomTarget), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );

            //付加ダメージの処理
            dmg_personal += applyAdditional2AdditionalDmg(*randomTarget, ctx, "skill", dmg_personal);
            if(randomTarget->isDebuffActive(DEBUFF_SPD_DOWN))
            {
                dmg_personal += applyGiftWeightlessAdditionalDmg_calc(*randomTarget, ctx, dmg_personal);
            }
            //ダメージを与える
            randomTarget->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }
        else
        {
            // 乱数生成の初期化
            isCrit = isCritical();

            //ダメージ計算
            dmg = mDamageCalc.Damage(this, randomTarget, Skill, -1, isCrit, 0.0f, 0.0f, ctx);
            dmg_personal += dmg;

            //靭性削り
            reductionToughness(*randomTarget, 10.0f, ELEMENT_IMAGINARY, ctx);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(randomTarget), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            lightCone->onCriticalHitLightCone(ctx, randomTarget, isCrit, id);

            //付加ダメージの処理
            dmg_personal += applyAdditional2AdditionalDmg(*randomTarget, ctx, "skill", dmg_personal);
            if(randomTarget->isDebuffActive(DEBUFF_SPD_DOWN))
            {
                dmg_personal += applyGiftWeightlessAdditionalDmg_calc(*randomTarget, ctx, dmg_personal);
            }
            //ダメージを与える
            randomTarget->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }
        dmg_total += dmg_personal;
        //敵１体に対しての処理
        //遺物の処理
        //光円錐の処理
        lightCone->onLastInspectEnemyLightCone(ctx, randomTarget, id);
         //キャラの処理 
        float roll = RandomGen::getRandomFloat();
        bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(mTable.Welt_SkillSpdDownTrajectoryTable.Get(), status.EffectHit, randomTarget->status.EffectRes, 0.0f));
        if(isDebuffHit)
        {
            applySkillSpdDownDebuff(*randomTarget, ctx);
        } 
    }

    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightCone->onLastSkillLightCone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

}

void Welt::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Welt::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 必殺技\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();;
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    for(auto& enemy : enemies)
    {
        targetEnemies.push_back(enemy);
    }


    //遺物の処理
    //光円錐の処理
    lightCone->onFirstUltimateLightCone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);
    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);
    applyAdditional3GainEp(target, ctx);
    

    for(auto& enemy : enemies)
    {
        dmg_personal = 0.0f;
        lightCone->onFirstInspectEnemyLightCone(ctx, enemy, id);   

        if(!enemy->isTargetable())
        {
             //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
            //付加ダメージの処理
            if(enemy->isDebuffActive(DEBUFF_SPD_DOWN))
            {
                dmg_personal += applyGiftWeightlessAdditionalDmg_calc(*enemy, ctx, dmg_personal);
            }
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
        else
        {
            for(int i = 0; i < UltHitCount; ++i)
            {
                
                //乱数生成の初期化
                isCrit = isCritical();
                // ダメージ計算
                dmg = mDamageCalc.Damage(this, enemy, Ultimate, i, isCrit, 0.0f, 0.0f, ctx);
                dmg_personal += dmg;

                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg), "CtoE", "ult_hit" );

                lightCone->onCriticalHitLightCone(ctx, enemy, isCrit, id);
            }

            //ログに記録
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
            //付加ダメージの処理
            if(enemy->isDebuffActive(DEBUFF_SPD_DOWN))
            {
                dmg_personal += applyGiftWeightlessAdditionalDmg_calc(*enemy, ctx, dmg_personal);
            }
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
            
            dmg_total += dmg_personal;
            //敵1体に対しての処理
            //遺物の処理
            //光遺物の処理
            lightCone->onLastInspectEnemyLightCone(ctx, enemy, id);
            //キャラの処理
            
            float roll = RandomGen::getRandomFloat();
            bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(ultBaseHitRate, status.EffectHit, enemy->status.EffectRes, 0.0f));

            if(isDebuffHit)
            {
                // デバフが命中した場合の処理をここに記述
                applyImprisonedDebuff(*enemy, ctx);
                applyUltSpdDownDebuff(*enemy, ctx);
                applyUltActionPointDebuff(*enemy, ctx);
            }
        }
    }

    //すべての敵の処理が終了した
    //遺物の処理
    //光円錐の処理
    lightCone->onLastUltimateLightCone(ctx, targetEnemies, select, id);
    //キャラの処理  
    onLastUltimateCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}

void Welt::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Welt::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
    applyAdditional1GainEp(ctx);
}

void Welt::onAlive(BattleContext& ctx)
{
}

void Welt::onDead(BattleContext& ctx)
{
}

void Welt::onTurnStart(BattleContext& ctx)
{
    applyAdditional3(ctx);
}

void Welt::onMyTurnStart(BattleContext& ctx)
{
}

void Welt::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Welt::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Welt::onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Welt::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Welt::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    //遺物の処理
    //光円錐の処理
    //キャラの処理
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    applyBuffsByDamageTaken(*this, ctx);
    Status_ClampHp(&status);
    if(!isAlive())
    {
        onDead(ctx);
        applyBuffsByDeath(*this, ctx);
    }

    printf("[%s] %dダメージ -> %d/%d\n",
    status.name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
    //キャラの処理
    //光円錐の処理
    //遺物の処理
}

void Welt::onUltWeightlessDebuff(Enemy& target, BattleContext& ctx)
{
    ActionPoints& ap = ctx.getActionPoints();
    TurnUnit* unit = ap.getSearchUnit(&target);
    if(unit)
    {
        ap.ActionPoints_minus_percent(unit, ultWeightlessRateByAttack);
    }

}


void Welt::applyAdditional1(std::vector<Enemy*>& target, Character& character, BattleContext& ctx)
{

    for(auto& enemy : target)
    {
        if(enemy->isBuffActive(DEBUFFID_WELT_ULT_WEIGHTLESS))
        {    
            // 追加能力1の処理をここに実装
            if(!character.isBuffActive(BUFFID_WELT_ADDITIONAL1))
            {
                BuffEntry buff;
                buff.sourceId = id; // アタッカーのIDを設定
                buff.uniqueId = -1;
                buff.either = BUFF;
                buff.buffId = BUFFID_WELT_ADDITIONAL1;
                buff.type = BUFF_ALL_DMG_UP; // 追加能力1のタイプを設定
                buff.isOwnBuff = (character.status.name == this->status.name ? true : false);
                buff.isChar = true;
                buff.isSkill = true;
                buff.isDoT = false;
                buff.value = additional1DmgBoost * buff.stack;
                buff.duration = 2; // 追加能力1のターン数を設定
                buff.stack = 1;
                character.addBuff(buff);
            }
            else 
            {
                for(auto& buff : character.buffs)
                {
                    if(buff.buffId == BUFFID_WELT_ADDITIONAL1)
                    {
                        removeBuffEffect(buff);
                        buff.stack += 1;
                        buff.duration = 2;
                        if(buff.stack <= additional1MaxStack) buff.value = additional1DmgBoost * buff.stack;
                        applyBuffEffect(buff);
                    }
                }
            }
            targetEnemies.clear();
            return;
        }
    }
}
