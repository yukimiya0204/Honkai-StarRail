#include <cstdio>
#include <ctime>


#include "SilverWolf.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"




SilverWolf::SilverWolf()
{
    //Character基底クラスのメンバを設定
    
    status.name = "SilverWolf";
    id   = JsonLoader::nameToId(status.name);
    printf("[SilverWolf コンストラクタ]id : %d\n", id);
    element = ELEMENT_QUANTUM;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    BasicAttackHitCount = 3;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

}

void SilverWolf::applySkill(Enemy& target, BattleContext& ctx)
{
    if(RandomGen::getRandomFloat() < mTable.SilverWolf_SkillBaseRateTrajectoryTable.Get())
    {
        Element element = selectCharactersElement(ctx.getParty());
        applyElementDebuff(target, ctx, element);
    }
} 

Element SilverWolf::selectCharactersElement(std::vector<Character*>& party)
{
    std::vector<Element> elements;
    for(Character* character : party)
    {
        elements.push_back(character->element);
    }

    int index = RandomGen::getRandomInt(0, elements.size() - 1);
    return elements[index];
}

BuffId SilverWolf::getElementToBuffId(Element element)
{
    switch(element)
    {
        case ELEMENT_PHYSICAL:
            return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING;
        case ELEMENT_FIRE:
            return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING;
        case ELEMENT_ICE:
            return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING;
        case ELEMENT_LIGHTNING:
            return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING;
        case ELEMENT_WIND:
            return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING;
        case ELEMENT_IMAGINARY:
            return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING;
        case ELEMENT_QUANTUM:
            return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING;
        default: return DEBUFFID_SILVERWOLF_SKILL_ELEMENT_NONE;
    }
}

bool SilverWolf::isElementDebuffApplied(Enemy& target)
{
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING; return true; }
    if(target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING; return true; }
    return false;
}

void SilverWolf::removeAppliedElementDebuff(Enemy& target, BuffId element)
{
    target.removeBuffByBuffId(element);
}

void SilverWolf::applyElementDebuff(Enemy& target, BattleContext& ctx, Element element)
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
    

void SilverWolf::applySkillElementResDebuff(Enemy& target, BattleContext& ctx, Element element)
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_RES_DOWN;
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
    buff.value = mTable.SilverWolf_SkillTrajectoryTable.Get();
    buff.duration = AdditionalAbility2_isOn ? 3 : 2; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_RES_DOWN);
    target.addBuff(buff);

    BuffEntry elementDebuff = buff;
    switch(element)
    {
        case ELEMENT_PHYSICAL:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING;
            break;
        case ELEMENT_FIRE:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING;
            break;
        case ELEMENT_ICE:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING;
            break;
        case ELEMENT_LIGHTNING:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING;
            break;
        case ELEMENT_WIND:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING;
            break;
        case ELEMENT_IMAGINARY:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING;
            break;
        case ELEMENT_QUANTUM:
            elementDebuff.buffId = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING;
            break;
        default: break;
    }
    elementDebuff.value = -1;
    elementDebuff.type = BUFF_DEBUFF_MAX;
    target.removeBuffByBuffId(elementDebuff.buffId);
    target.addBuff(elementDebuff);

}

void SilverWolf::applySkillAllElementResDebuff(Enemy& target, BattleContext& ctx)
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
        buff.buffId = DEBUFFID_SILVERWOLF_SKILL_ALL_ELEMENT_RES_DOWN;
        buff.type = DEBUFF_ALL_ELEMENT_RES_DOWN; 
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.value = mTable.SilverWolf_SkillAllElementResDownTrajectoryTable.Get();
        buff.duration = 2; 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_SKILL_ALL_ELEMENT_RES_DOWN);
        target.addBuff(buff);
    }

   
}


void SilverWolf::applyUltDefDownDebuff(Enemy& target, BattleContext& ctx)
{
    Damage d;
    if(RandomGen::getRandomFloat() < d.DebuffHitRate_calc(
        mTable.SilverWolf_UltBaseRateTrajectoryTable.Get(), status.EffectHit, target.status.EffectRes, 0.0f)
    )
    {
        BuffEntry buff = {};
        buff.sourceId = id; 
        buff.uniqueId = -1;
        buff.either = DEBUFF;
        buff.buffId = DEBUFFID_SILVERWOLF_ULT_DEF_DOWN;
        buff.type = DEBUFF_DEF_DOWN; 
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.value = mTable.SilverWolf_UltDefDownTrajectoryTable.Get();
        buff.duration = 3; 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ULT_DEF_DOWN);
        target.addBuff(buff);
    }
}

//天賦
void SilverWolf::applyGift(Enemy& target, BattleContext& ctx)
{
    Damage d;
    if(RandomGen::getRandomFloat() < d.DebuffHitRate_calc(
        mTable.SilverWolf_GiftBaseRateTrajectoryTable.Get(), status.EffectHit, target.status.EffectRes, 0.0f)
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


void SilverWolf::applyGiftAtkDownDebuff(Enemy& target, BattleContext& ctx)
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_GIFT_ATK_DOWN;
    buff.type = DEBUFF_ATK_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.SilverWolf_GiftAtkDownTrajectoryTable.Get();
    buff.duration = AdditionalAbility1_isOn ? 4 : 3; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_GIFT_ATK_DOWN);
    target.addBuff(buff);

}

void SilverWolf::applyGiftDefDownDebuff(Enemy& target, BattleContext& ctx)
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_GIFT_DEF_DOWN;
    buff.type = DEBUFF_DEF_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.SilverWolf_GiftDefDownTrajectoryTable.Get();
    buff.duration = AdditionalAbility1_isOn ? 4 : 3; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_GIFT_DEF_DOWN);
    target.addBuff(buff);

}

void SilverWolf::applyGiftSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_SILVERWOLF_GIFT_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.SilverWolf_GiftSpdDownTrajectoryTable.Get();
    buff.duration = AdditionalAbility1_isOn ? 4 : 3; 
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_GIFT_SPD_DOWN);
    target.addBuff(buff);
}

void SilverWolf::applyAdditional3(Enemy& target, BattleContext& ctx)
{
    auto condition = [](BuffEntry x) {return x.either == DEBUFF; };

    int count = std::count_if(target.buffs.begin(), target.buffs.end(), condition);
    printf("Number of debuffs on target: %d\n", count);

    if(count >= 3 && target.isBuffActive(DEBUFFID_SILVERWOLF_SKILL_ALL_ELEMENT_RES_DOWN))
    {
        BuffEntry& buff = target.getBuff(DEBUFFID_SILVERWOLF_SKILL_ALL_ELEMENT_RES_DOWN);
        buff.value += AdditionalAbility3_DebuffRate;
    }
}

SilverWolf::~SilverWolf()
{
    //何もしない
}




void SilverWolf::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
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
                case 0: {basicTrajectry = mTable.SilverWolf_BasicTrajectoryTable.Get() * 0.25f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = mTable.SilverWolf_BasicTrajectoryTable.Get() * 0.25f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
                case 2: {basicTrajectry = mTable.SilverWolf_BasicTrajectoryTable.Get() * 0.50f;  printf("basicTrajectry2%.3f\n", basicTrajectry); break;}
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

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り 
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_QUANTUM, id);
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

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
    resetEnemyFirstToughness(ctx);
}


void SilverWolf::useSkill(Enemy& target, BattleContext& ctx, int select)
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
    applyAdditional3(target, ctx);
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

        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
        
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
    }
    //靭性削り
    if(!target.isToughnessBreak())
    {
        target.reduceToughness(ctx, 20.0f, ELEMENT_QUANTUM, id); //変更
    }
    //ログに記録
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        
    //ダメージを与える
    target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);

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
    applySkill(target, ctx);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

}

void SilverWolf::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void SilverWolf::useUltimate(Enemy& target, BattleContext& ctx, int select)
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
            d.BaseDmg_calc(status.RealAtk, mTable.SilverWolf_UltTrajectoryTable.Get(), d.BaseDmg_Additive_calc(this, ctx, &target, "ult")),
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
    applyUltDefDownDebuff(target, ctx);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}

void SilverWolf::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void SilverWolf::onBattleStart(BattleContext& ctx)
{
}

void SilverWolf::onAlive(BattleContext& ctx)
{
}

void SilverWolf::onDead(BattleContext& ctx)
{
}

void SilverWolf::onTurnStart(BattleContext& ctx)
{
}

void SilverWolf::onMyTurnStart(BattleContext& ctx)
{
}

void SilverWolf::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void SilverWolf::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void SilverWolf::onHealStart(Character& target, BattleContext& ctx)
{
}

void SilverWolf::onHealEnd(Character& target, BattleContext& ctx)
{
}

void SilverWolf::onHealedStart(Character& target, BattleContext& ctx)
{
}

void SilverWolf::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void SilverWolf::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void SilverWolf::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void SilverWolf::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
}

