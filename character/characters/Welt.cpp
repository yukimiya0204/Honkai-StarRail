#include <cstdio>
#include <ctime>

#include "Welt.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/ActionPoints.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"



Welt::Welt()
{
    //Character基底クラスのメンバを設定
    name = "Welt";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_IMAGINARY;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 6; //1~ 7
    SkillTrajectory = 10;//1~ 12
    UltTrajectory = 10;//1~ 12
    GiftTrajectory = 10;//1~ 12

    BasicAttackHitCount = 1;
    SkillHitCount = 4;
    UltHitCount = 2;

    Additional2MultiplierForBasic = 0.80f;
    Additional2MultiplierForSkill = 1.20f;

    Additional3EffectHitLimit = 40.0f;
    Additional3AtkBoost = 0.20f;
    Additional3MaxStack = 4;
    Additional3OverFlowStep = 10.0f;

    ultBaseHitRate = 50.0f;
    ultWeightlessRateByAttack = 0.04f;
    additional1DmgBoost = 0.10f;
    additional1MaxStack = 10;

}

float Welt::BasicTrajectoryTable() const 
{
    // Lv.1～Lv.7: 50%, 60%, 70%, 80%, 90%, 100%, 110%
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Welt::SkillTrajectoryTable() const 
{
    const float table[] = 
    {
        0.36f, 0.396f, 0.432f, 0.468f, 0.504f, 0.54f, 
        0.585f, 0.63f, 0.675f, 0.72f, 0.756f, 0.792f
    };
    return table[SkillTrajectory - 1];
}

float Welt::SkillSpdDownTrajectoryTable() const 
{
    const float table[] = 
    {
        0.65f, 0.66f, 0.67f, 0.68f, 0.69f, 0.70f, 
        0.7125f, 0.725f, 0.7375f, 0.75f, 0.76f, 0.77f
    };
    return table[SkillTrajectory - 1];
}

float Welt::UltTrajectoryTable() const 
{
    const float table[] = 
    {
        0.90f, 0.96f, 1.02f, 1.08f, 1.14f, 1.20f, 
        1.275f, 1.35f, 1.425f, 1.50f, 1.56f, 1.62f
    };
    return table[UltTrajectory - 1];
}

float Welt::UltActionPointDownTrajectoryTable() const 
{
    // 6%, 6.6%, 7.2%, 7.8%, 8.4%, 9%, 9.8%, 10.5%, 11.3%, 12%, 12.6%, 13.2%
    const float table[] = 
    { 
        0.06f, 0.066f, 0.072f, 0.078f, 0.084f, 0.09f, 
        0.098f, 0.105f, 0.113f, 0.12f, 0.126f, 0.132f
    };
    return table[UltTrajectory - 1];
}

/*
float Welt::UltSpdDownTrajectoryTable() const 
{
    const float table[] = 
    {
        0.32f, 0.328f, 0.336f, 0.344f, 0.352f, 0.36f, 
        0.37f, 0.38f, 0.39f, 0.40f, 0.408f, 0.416f

    };
    return table[UltTrajectory - 1];
}
*/

float Welt::GiftTrajectoryTable() const 
{
    // 50%, 55%, 60%, 65%, 70%, 75%, 81.3%, 87.5%, 93.8%, 100%, 105%, 110%
    const float table[] = 
    { 
        0.50f, 0.55f, 0.60f, 0.65f, 0.70f, 0.75f, 
        0.813f, 0.875f, 0.938f, 1.00f, 1.05f, 1.10f
 
    };
    return table[GiftTrajectory - 1];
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
        ap.ActionPoints_minus_percent(unit, UltActionPointDownTrajectoryTable());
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
    Damage d;
    float dmg_total = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;

    if(!target.isTargetable())
    {
        //ロブに追加
        BattleLog::addDamage(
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
            "additional_total"
        );
        return dmg_total;
    }
    else
    {

        // 乱数生成 of 初期化
        float roll = RandomGen::getRandomFloat();
        isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;
            if(isCritOnAttack == false) isCritOnAttack = true;   
        }
        // ダメージ計算
        float dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, GiftTrajectoryTable(), 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Imaginary_DMG_Boost, status.Additional_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Imaginary_RES, status.Imaginary_RES_PEN),
            d.DMGTaken_calc(status.Imaginary_DMG_Taken, status.Additional_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );
        dmg_total += dmg;
        // ログに追加
        BattleLog::addDamage(
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total + currentDmg)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "additional_total"
        );
        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, &target);
        }
        return dmg_total;
    }
}

void Welt::applyAdditional1GainEp(BattleContext& ctx)
{
    gainEP(30.0f);
}

float Welt::applyAdditional2AdditionalDmg(Enemy& target, BattleContext& ctx, std::string trajectoryType, float currentDmg)
{
    Damage d;
    float dmg_total = 0.0f;
    float Additional2Trajectory = 0.0f;

    if(trajectoryType == "basic")
    {
        Additional2Trajectory = BasicTrajectoryTable() * Additional2MultiplierForBasic;
    }
    else if(trajectoryType == "skill")
    {
        Additional2Trajectory = SkillTrajectoryTable() * Additional2MultiplierForSkill;
    }


    if(!target.isTargetable())
    {
        //ロブに追加
        BattleLog::addDamage(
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
            "additional_total"
        );
        return dmg_total;
    }
    else
    {
        // 乱数生成 of 初期化
        float roll = RandomGen::getRandomFloat();
        bool isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
        }
        // ダメージ計算
        float dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, Additional2Trajectory, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Imaginary_DMG_Boost, status.Additional_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Imaginary_RES, status.Imaginary_RES_PEN),
            d.DMGTaken_calc(status.Imaginary_DMG_Taken, status.Additional_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );
        dmg_total += dmg;

        // ログに追加
        BattleLog::addDamage(
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total + currentDmg)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "additional_total"
        );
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
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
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
        float basicTrajectry = 0.0f;
        basicTrajectry = BasicTrajectoryTable();

        // 乱数生成 of 初期化
        float roll = RandomGen::getRandomFloat();
        isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
            if(isCritOnAttack == false) isCritOnAttack = true;
        }

        //ダメージ計算
        float dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Imaginary_DMG_Boost, status.Basic_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Imaginary_RES, status.Imaginary_RES_PEN),
            d.DMGTaken_calc(status.Imaginary_DMG_Taken, status.Basic_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );

        dmg_total += dmg;

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_IMAGINARY, id);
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
            "basic_total"
        );
        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, &target);
        }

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
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
}

void Welt::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectry = 0.0f;
    skillTrajectry = SkillTrajectoryTable();
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onSkill(this, ctx, targetEnemies);
        lightCone->onAttack(this, ctx, targetEnemies);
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
    //EPの追加
    gainEP(30.0f);

    Damage d;
    printf("[%s] スキル\n", name.c_str());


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
            "skill_total"
        );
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
        float roll = RandomGen::getRandomFloat();
        isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
        }

        //ダメージ計算
        dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Imaginary_DMG_Boost, status.Skill_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Imaginary_RES, status.Imaginary_RES_PEN),
            d.DMGTaken_calc(status.Imaginary_DMG_Taken, status.Skill_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );

        dmg_total += dmg;

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_IMAGINARY, id);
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
            "skill_total"
        );

        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, &target);
        }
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
    if(isSamePath)
    {
        if(isSamePath) lightCone->onInspectEnemyEnd(this, ctx, &target);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
        }
    }
    //キャラの処理
    float roll = RandomGen::getRandomFloat();
    bool isDebuffHit = (roll < d.DebuffHitRate_calc(SkillSpdDownTrajectoryTable(), status.EffectHit, target.status.EffectRes, 0.0f));
    if(isDebuffHit)
    {
        applySkillSpdDownDebuff(target, ctx);
    }


    for(int i = 0; i < SkillHitCount; i++)
    {
        float dmg_personal = 0.0f;

        // 乱数生成の初期化
        int idx = RandomGen::getRandomInt(0, enemies.size() - 1);
        Enemy* randomTarget = enemies[idx];
        targetEnemies.push_back(randomTarget);

        if(isSamePath) lightCone->onInspectEnemy(this, ctx, randomTarget);

        if(!randomTarget->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                randomTarget->status.MaxHp, randomTarget->status.CurrentHp,
                randomTarget->status.MaxToughness, randomTarget->status.Toughness,
                randomTarget->status.MaxEP, randomTarget->status.CurrentEP,
                randomTarget->status.MaxShield, randomTarget->status.Shield,
                this->name, randomTarget->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "skill_total"
            );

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
            float roll = RandomGen::getRandomFloat();
            isCrit = false;

            if(roll < status.CritRate)
            {
                isCrit = true;    
            }

            //ダメージ計算
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Imaginary_DMG_Boost, status.Skill_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(randomTarget->status.Level,
                status.Level,  randomTarget->status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(randomTarget->status.Imaginary_RES, status.Imaginary_RES_PEN),
                d.DMGTaken_calc(status.Imaginary_DMG_Taken, status.Skill_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(randomTarget->status.Toughness),
                &randomTarget->getStatus()
            );

            dmg_personal += dmg;

            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                randomTarget->status.MaxHp, math.sub(randomTarget->status.CurrentHp, static_cast<int>(dmg_personal)),
                randomTarget->status.MaxToughness, randomTarget->status.Toughness,
                randomTarget->status.MaxEP, randomTarget->status.CurrentEP,
                randomTarget->status.MaxShield, randomTarget->status.Shield,
                this->name, randomTarget->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "skill_total"
            );

            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, randomTarget);
            }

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
        if(isSamePath)
        {
            lightCone->onInspectEnemyEnd(this, ctx, randomTarget);
            if(randomTarget->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, randomTarget);
            if(!randomTarget->isAlive()) lightCone->onWarmerKill(this, ctx);
        }
        for(int i = 0; i < party.size(); i++)
        {
            if(party[i]->isSamePath)
            {
                if(randomTarget->isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
                if(!randomTarget->isAlive())                   party[i]->lightCone->onKill(party[i], ctx);
            }
        }
        //キャラの処理 
        float roll = RandomGen::getRandomFloat();
        bool isDebuffHit = (roll < d.DebuffHitRate_calc(SkillSpdDownTrajectoryTable(), status.EffectHit, randomTarget->status.EffectRes, 0.0f));
        if(isDebuffHit)
        {
            applySkillSpdDownDebuff(*randomTarget, ctx);
        } 
    }

    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onSkillEnd(this, ctx, targetEnemies);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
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
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    for(auto& e : enemies)
    {
        if(e->isFirstToughnessBreak())
        {
            e->resetFirstToughness();
        }
    }

}

void Welt::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Welt::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();;
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    for(auto& enemy : enemies)
    {
        targetEnemies.push_back(enemy);
    }


    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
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
    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);
    applyAdditional3GainEp(target, ctx);
    

    Damage d;
    printf("[%s] 必殺技\n", name.c_str());

    for(auto& enemy : enemies)
    {
        if(isSamePath) lightCone->onInspectEnemy(this, ctx, enemy);

        float dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
             //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                enemy->status.MaxHp, enemy->status.CurrentHp,
                enemy->status.MaxToughness, enemy->status.Toughness,
                enemy->status.MaxEP, enemy->status.CurrentEP,
                enemy->status.MaxShield, enemy->status.Shield,
                this->name, enemy->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "ult_total"
            );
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
                switch(i)
                {
                    case 0: {ultTrajectry = UltTrajectoryTable() * 0.10f;  printf("UltTrajectory0%.3f\n", ultTrajectry); break;}
                    case 1: {ultTrajectry = UltTrajectoryTable() * 0.90f;  printf("UltTrajectory1%.3f\n", ultTrajectry); break;}
                    default: break;
                }
                //乱数生成の初期化
                float roll = RandomGen::getRandomFloat();
                isCrit = false;

                if(roll < status.CritRate)
                {
                    isCrit = true;    
                    if(isCritOnAttack == false) isCritOnAttack = true;
                }

                // ダメージ計算
                dmg = d.Damage_calc
                (
                    d.BaseDmg_calc(status.RealAtk, ultTrajectry, 0),
                    d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                    d.DamageCoefficient_calc(status.Imaginary_DMG_Boost, status.Ult_DMG_Boost),
                    d.WeakMultiplier(status.Weaken),
                    d.DamageCalc_defMultiplier(enemy->status.Level,
                    status.Level,  enemy->status.Def, 0.0f, status.def_Ignore),
                    d.AttributeRes_calc(enemy->status.Imaginary_RES, status.Imaginary_RES_PEN),
                    d.DMGTaken_calc(status.Imaginary_DMG_Taken, status.Ult_DMG_Taken),
                    d.DMG_Mitigation_Multiplier(buffs),
                    d.BreakMulti_calc(enemy->status.Toughness),
                    &enemy->getStatus()
                );
                dmg_personal += dmg;

                //ログに記録
                BattleLog::addDamage
                (
                    status.MaxHp, status.CurrentHp,
                    status.MaxToughness, status.Toughness,
                    status.MaxEP, status.CurrentEP,
                    status.MaxShield, status.Shield,
                    enemy->status.MaxHp, math.sub(enemy->status.CurrentHp, static_cast<int>(dmg)),
                    enemy->status.MaxToughness, enemy->status.Toughness,
                    enemy->status.MaxEP, enemy->status.CurrentEP,
                    enemy->status.MaxShield, enemy->status.Shield,
                    this->name, enemy->name, static_cast<int>(dmg), false,
                    "CtoE",
                    "ult_hit"
                );

                if(isSamePath && isCrit)
                {
                    lightCone->onWarmerCriticalHit(this, ctx, enemy);
                }
            }

            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                enemy->status.MaxHp, math.sub(enemy->status.CurrentHp, static_cast<int>(dmg_personal)),
                enemy->status.MaxToughness, enemy->status.Toughness,
                enemy->status.MaxEP, enemy->status.CurrentEP,
                enemy->status.MaxShield, enemy->status.Shield,
                this->name, enemy->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "ult_total"
            );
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
            if(isSamePath)
            {
                if(isSamePath) lightCone->onInspectEnemyEnd(this, ctx, enemy);
                if(enemy->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, enemy);
                if(!enemy->isAlive()) lightCone->onWarmerKill(this, ctx);
            }
            for(int i = 0; i < party.size(); i++)
            {
                if(party[i]->isSamePath)
                {
                    if(enemy->isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
                    if(!enemy->isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
                }
            }
            //キャラの処理
            
            float roll = RandomGen::getRandomFloat();
            bool isDebuffHit = (roll < d.DebuffHitRate_calc(ultBaseHitRate, status.EffectHit, enemy->status.EffectRes, 0.0f));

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
    //光遺物の処理
    if(isSamePath) 
    {
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onUltimate(this, ctx, targetEnemies);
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
    for(auto& e : enemies)
    {
        if(e->isFirstToughnessBreak())
        {
            e->resetFirstToughness();
        }
    }
    
}

void Welt::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Welt::onBattleStart(BattleContext& ctx)
{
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

void Welt::onMyTurnEnd(BattleContext& ctx)
{
}

void Welt::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onHealStart(Character& target, BattleContext& ctx)
{
}

void Welt::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Welt::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Welt::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Welt::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Welt::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Welt::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Welt::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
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
    name.c_str(), dmg, 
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
                buff.isOwnBuff = (character.name == this->name ? true : false);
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


