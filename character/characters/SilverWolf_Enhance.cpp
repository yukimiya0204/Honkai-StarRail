#include <cstdio>
#include <ctime>


#include "SilverWolf_Enhanced.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"




SilverWolf_Enhanced::SilverWolf_Enhanced()
{
    //Character基底クラスのメンバを設定
    
    name = "SilverWolf_Enhanced";
    id   = JsonLoader::nameToId(name);
    printf("[SilverWolf コンストラクタ]id : %d\n", id);
    element = ELEMENT_QUANTUM;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 2; //1~ 7
    SkillTrajectory = 4;//1~ 12
    UltTrajectory = 4;//1~ 12
    GiftTrajectory = 5;//1~ 12

    BasicAttackHitCount = 3;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

}

float SilverWolf_Enhanced::BasicTrajectoryTable() const
{
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float SilverWolf_Enhanced::SkillTrajectoryTable()const
{
    const float table[] = { 1.10f, 1.21f, 1.32f, 1.43f, 1.54f, 1.65f, 1.7875f, 1.925f, 2.0625f, 2.20f, 2.31f, 2.42f };
    return table[SkillTrajectory - 1];
}

float SilverWolf_Enhanced::SkillBaseRateTrajectoryTable() const
{
    const float table[] = { 1.00f, 1.10f, 1.20f, 1.30f, 1.40f, 1.50f, 1.625f, 1.75f, 1.875f, 2.00f, 2.10f, 2.20f };
    return table[SkillTrajectory - 1];
}

float SilverWolf_Enhanced::SkillAllElementResDownTrajectoryTable() const
{
    const float table[] = { 0.10f, 0.11f, 0.12f, 0.13f, 0.14f, 0.15f, 0.1625f, 0.175f, 0.1875f, 0.20f, 0.21f, 0.22f };
    return table[SkillTrajectory - 1];
}

float SilverWolf_Enhanced::UltTrajectoryTable() const
{
    const float table[] = { 0.30f, 0.32f, 0.34f, 0.36f, 0.38f, 0.40f, 0.425f, 0.45f, 0.475f, 0.50f, 0.52f, 0.54f };
    return table[UltTrajectory - 1];
}

float SilverWolf_Enhanced::UltBaseRateTrajectoryTable() const
{
    const float table[] = { 2.10f, 2.24f, 2.38f, 2.52f, 2.66f, 2.80f, 2.975f, 3.15f, 3.325f, 3.50f, 3.64f, 3.78f };
    return table[UltTrajectory - 1];
}

float SilverWolf_Enhanced::UltDefDownTrajectoryTable() const
{
    const float table[] = { 0.10f, 0.11f, 0.12f, 0.13f, 0.14f, 0.15f, 0.1625f, 0.175f, 0.1875f, 0.20f, 0.21f, 0.22f };
    return table[UltTrajectory - 1];
}
    
float SilverWolf_Enhanced::GiftAtkDownTrajectoryTable() const
{
    const float table[] = { 0.15f, 0.155f, 0.16f, 0.165f, 0.17f, 0.175f, 0.18125f, 0.1875f, 0.19375f, 0.20f, 0.205f, 0.21f };
    return table[GiftTrajectory - 1];
}   

float SilverWolf_Enhanced::GiftDefDownTrajectoryTable() const
{
    const float table[] = { 0.15f, 0.165f, 0.18f, 0.195f, 0.21f, 0.225f, 0.24375f, 0.2625f, 0.28125f, 0.30f, 0.315f, 0.33f };
    return table[GiftTrajectory - 1];
}

float SilverWolf_Enhanced::GiftSpdDownTrajectoryTable() const
{
    const float table[] = { 0.50f, 0.51f, 0.52f, 0.53f, 0.54f, 0.55f, 0.5625f, 0.575f, 0.5875f, 0.60f, 0.61f, 0.62f };
    return table[GiftTrajectory - 1];
}

float SilverWolf_Enhanced::GiftBaseRateTrajectoryTable() const
{
    const float table[] = { 0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40625f, 0.4375f, 0.46875f, 0.50f, 0.525f, 0.55f };
    return table[GiftTrajectory - 1];
}



void SilverWolf_Enhanced::applySkill(Enemy& target, BattleContext& ctx)
{
    if(RandomGen::getRandomFloat() < SkillBaseRateTrajectoryTable())
    {
        Element element = selectCharactersElement(ctx.getParty());
        applyElementDebuff(target, ctx, element);
    }
} 

Element SilverWolf_Enhanced::selectCharactersElement(std::vector<Character*>& party)
{
    std::vector<Element> elements;
    for(Character* character : party)
    {
        elements.push_back(character->element);
    }

    int index = RandomGen::getRandomInt(0, elements.size() - 1);
    return elements[index];
}

Element SilverWolf_Enhanced::getElementFromBuffId(BuffId buffId)
{
    switch(buffId)
    {
        case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING:
            return ELEMENT_PHYSICAL;
        case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING:
            return ELEMENT_FIRE;
        case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING:
            return ELEMENT_ICE;
        case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING:
            return ELEMENT_LIGHTNING;
        case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING:
            return ELEMENT_WIND;
        case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING:
            return ELEMENT_IMAGINARY;
        case DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING:
            return ELEMENT_QUANTUM;
        default: return ELEMENT_MAX;
    }
}

BuffId SilverWolf_Enhanced::getElementToBuffId(Element element)
{
    switch(element)
    {
        case ELEMENT_PHYSICAL:
            return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING;
        case ELEMENT_FIRE:
            return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING;
        case ELEMENT_ICE:
            return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING;
        case ELEMENT_LIGHTNING:
            return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING;
        case ELEMENT_WIND:
            return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING;
        case ELEMENT_IMAGINARY:
            return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING;
        case ELEMENT_QUANTUM:
            return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING;
        default: return DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_NONE;
    }
}

bool SilverWolf_Enhanced::isElementDebuffApplied(Enemy& target)
{
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING; return true; }
    return false;
}

void SilverWolf_Enhanced::removeAppliedElementDebuff(Enemy& target, BuffId element)
{
    target.removeBuffByBuffId(element);
}

void SilverWolf_Enhanced::applyElementDebuff(Enemy& target, BattleContext& ctx, Element element)
{
    for(int i = 0; i < target.weakCount; ++i)
    {
        if(target.weakList[i] == element && AppliedElement != getElementToBuffId(element))
        {
            return;
        }
    }

    if(isElementDebuffApplied(target))
    {
        removeAppliedElementDebuff(target, AppliedElement); //弱点を取り除く
        target.weakList.push_back(element);
        applySkillElementResDebuff(target, ctx, element);
    }
    else
    {
        target.weakList.push_back(element);
        applySkillElementResDebuff(target, ctx, element);
    }
}
    

void SilverWolf_Enhanced::applySkillElementResDebuff(Enemy& target, BattleContext& ctx, Element element)
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_RES_DOWN;
    switch(element)
    {
        case ELEMENT_PHYSICAL:
            buff.type = DEBUFF_PHYSICAL_RES_DOWN;
            break;
        case ELEMENT_FIRE:
            buff.type = DEBUFF_FIRE_RES_DOWN;
            break;
        case ELEMENT_ICE:
            buff.type = DEBUFF_ICE_RES_DOWN;
            break;
        case ELEMENT_LIGHTNING:
            buff.type = DEBUFF_LIGHTNING_RES_DOWN;
            break;
        case ELEMENT_WIND:
            buff.type = DEBUFF_WIND_RES_DOWN;
            break;
        case ELEMENT_IMAGINARY:
            buff.type = DEBUFF_IMAGINARY_RES_DOWN;
            break;
        case ELEMENT_QUANTUM:
            buff.type = DEBUFF_QUANTUM_RES_DOWN;
            break;
        default: break;
    }
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = SkillTrajectoryTable();
    buff.duration = 3; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_RES_DOWN);
    target.addBuff(buff);

    BuffEntry elementDebuff = buff;
    switch(element)
    {
        case ELEMENT_PHYSICAL:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING;
            break;
        case ELEMENT_FIRE:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING;
            break;
        case ELEMENT_ICE:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING;
            break;
        case ELEMENT_LIGHTNING:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING;
            break;
        case ELEMENT_WIND:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING;
            break;
        case ELEMENT_IMAGINARY:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING;
            break;
        case ELEMENT_QUANTUM:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING;
            break;
        default: break;
    }
    elementDebuff.value = -1;
    elementDebuff.type = BUFF_DEBUFF_MAX;
    target.removeBuffByBuffId(elementDebuff.buffId);
    target.addBuff(elementDebuff);

}

void SilverWolf_Enhanced::applySkillAllElementResDebuff(Enemy& target, BattleContext& ctx)
{
    Damage d;
    if(RandomGen::getRandomFloat() < d.DebuffHitRate_calc(
        SkillBaseRate, status.EffectHit, target.status.EffectRes, 0.0f)
    )
    {
        BuffEntry buff = {};
        buff.sourceId = id; 
        buff.uniqueId = -1;
        buff.either = DEBUFF;
        buff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ALL_ELEMENT_RES_DOWN;
        buff.type = DEBUFF_ALL_ELEMENT_RES_DOWN; 
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.value = SkillAllElementResDownTrajectoryTable();
        buff.duration = 2; 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ALL_ELEMENT_RES_DOWN);
        target.addBuff(buff);
    }

   
}


void SilverWolf_Enhanced::applyUltDefDownDebuff(Enemy& target, BattleContext& ctx)
{
    Damage d;
    if(RandomGen::getRandomFloat() < d.DebuffHitRate_calc(
        UltBaseRateTrajectoryTable(), status.EffectHit, target.status.EffectRes, 0.0f)
    )
    {
        BuffEntry buff = {};
        buff.sourceId = id; 
        buff.uniqueId = -1;
        buff.either = DEBUFF;
        buff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_ULT_DEF_DOWN;
        buff.type = DEBUFF_DEF_DOWN; 
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.value = UltDefDownTrajectoryTable();
        buff.duration = 3; 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_ULT_DEF_DOWN);
        target.addBuff(buff);
    }
}

//天賦
void SilverWolf_Enhanced::applyGift(Enemy& target, BattleContext& ctx)
{
    Damage d;
    if(RandomGen::getRandomFloat() < d.DebuffHitRate_calc(
        GiftBaseRateTrajectoryTable(), status.EffectHit, target.status.EffectRes, 0.0f)
    )
    {
        int rand = RandomGen::getRandomInt(0, 3);
        switch(rand)
        {
            case 0:
                applyGiftAtkDownDebuff(target, ctx);
                break;
            case 1:
                applyGiftDefDownDebuff(target, ctx);
                break;
            case 2:
                applyGiftSpdDownDebuff(target, ctx);
                break;
            default: break;
        }
    }
}


void SilverWolf_Enhanced::applyGiftAtkDownDebuff(Enemy& target, BattleContext& ctx)
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_GIFT_ATK_DOWN;
    buff.type = DEBUFF_ATK_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = GiftAtkDownTrajectoryTable();
    buff.duration = AdditionalAbility1_isOn ? 4 : 3; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_GIFT_ATK_DOWN);
    target.addBuff(buff);

}

void SilverWolf_Enhanced::applyGiftDefDownDebuff(Enemy& target, BattleContext& ctx)
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_GIFT_DEF_DOWN;
    buff.type = DEBUFF_DEF_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = GiftDefDownTrajectoryTable();
    buff.duration = AdditionalAbility1_isOn ? 4 : 3; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_GIFT_DEF_DOWN);
    target.addBuff(buff);

}

void SilverWolf_Enhanced::applyGiftSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_GIFT_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = GiftSpdDownTrajectoryTable();
    buff.duration = AdditionalAbility1_isOn ? 4 : 3; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_GIFT_SPD_DOWN);
    target.addBuff(buff);
}

void SilverWolf_Enhanced::applyAdditional3()
{
    if(isBuffActive(DEBUFFID_SILVERWOLF_ENHANCED_ADDITIONAL3))
    {
        int stack = status.EffectHit / AddtionalAbility3_threshold;
        BuffEntry& buff = getBuff(DEBUFFID_SILVERWOLF_ENHANCED_ADDITIONAL3);
        if(!(stack == buff.stack))
        {
            removeBuffEffect(buff);
            buff.stack = stack;
            buff.value = AdditionalAbility3_AtkBoostRate * stack;
            applyBuffEffect(buff);
        }
    }
    else
    {
        BuffEntry buff = {};
        buff.sourceId = id; 
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = DEBUFFID_SILVERWOLF_ENHANCED_ADDITIONAL3;
        buff.type = BUFF_ATK_UP; 
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.stack = status.EffectHit / AddtionalAbility3_threshold;
        buff.value = AdditionalAbility3_AtkBoostRate * buff.stack;
        buff.duration = -1; 
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;

        addBuff(buff);
    }
}

SilverWolf_Enhanced::~SilverWolf_Enhanced()
{
    //何もしない
}




void SilverWolf_Enhanced::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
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
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.25f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.25f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
                case 2: {basicTrajectry = BasicTrajectoryTable() * 0.50f;  printf("basicTrajectry2%.3f\n", basicTrajectry); break;}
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
                d.DamageCoefficient_calc(status.Quantum_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Quantum_RES, status.Quantum_RES_PEN),
                d.DMGTaken_calc(status.Quantum_DMG_Taken, status.Basic_DMG_Taken),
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
            target.reduceToughness(ctx, 10.0f, ELEMENT_QUANTUM, id);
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


void SilverWolf_Enhanced::useSkill(Enemy& target, BattleContext& ctx, int select)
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
            d.DamageCoefficient_calc(status.Quantum_DMG_Boost, status.Skill_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level, target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Quantum_RES, status.Quantum_RES_PEN),
            d.DMGTaken_calc(status.Quantum_DMG_Taken, status.Skill_DMG_Taken),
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
        target.reduceToughness(ctx, 20.0f, ELEMENT_QUANTUM, id); //変更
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
        
    //ダメージを与える
    target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);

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
    applySkill(target, ctx);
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

void SilverWolf_Enhanced::useUltimate(Enemy& target, BattleContext& ctx, int select)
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
            d.DamageCoefficient_calc(status.Quantum_DMG_Boost, status.Ult_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Quantum_RES, status.Quantum_RES_PEN),
            d.DMGTaken_calc(status.Quantum_DMG_Taken, status.Ult_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );

        dmg_total += dmg;
        
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_QUANTUM, id);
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
    applyUltDefDownDebuff(target, ctx);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
    
}

void SilverWolf_Enhanced::onBattleStart(BattleContext& ctx)
{
    if(AdditionalAbility2_isOn) gainEP(5.0f);
    if(AdditionalAbility3_isOn) applyAdditional3();
}

void SilverWolf_Enhanced::onMyTurnStart(BattleContext& ctx)
{
    if(AdditionalAbility2_isOn) gainEP(20.0f);
    if(AdditionalAbility3_isOn) applyAdditional3();
}

void SilverWolf_Enhanced::onHealStart(Character& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onHealEnd(Character& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onHealedStart(Character& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
    if(isElementDebuffApplied(target))
    {
        removeAppliedElementDebuff(target, AppliedElement);
        std::vector<Enemy*>& enemies = ctx.getEnemies();
        std::vector<Enemy*> eliteEnemies;
        for(Enemy* enemy : enemies)
        {
            if(enemy->isEliteEnemy)
            {
                eliteEnemies.push_back(enemy);
            }
        }

        if(!eliteEnemies.empty())
        {
            int randomIndex = RandomGen::getRandomInt(0, eliteEnemies.size() - 1);
            Enemy* selectedEliteEnemy = eliteEnemies[randomIndex];
            applyElementDebuff(*selectedEliteEnemy, ctx, getElementFromBuffId(AppliedElement));
        }
        else
        {
            int randomIndex = RandomGen::getRandomInt(0, enemies.size() - 1);
            Enemy* selectedEnemy = enemies[randomIndex];
            applyElementDebuff(*selectedEnemy, ctx, getElementFromBuffId(AppliedElement));
        }
    }
}

