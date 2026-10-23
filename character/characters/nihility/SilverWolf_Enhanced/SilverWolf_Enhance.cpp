#include <cstdio>
#include <ctime>


#include "SilverWolf_Enhanced.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"




SilverWolf_Enhanced::SilverWolf_Enhanced()
{
    //Character基底クラスのメンバを設定
    
    status.name = "SilverWolf_Enhanced";
    id   = JsonLoader::nameToId(status.name);
    printf("[SilverWolf コンストラクタ]id : %d\n", id);
    element = ELEMENT_QUANTUM;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);

    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    BasicAttackHitCount = 3;

    status.AdditionalAbility1_isOn = true;//昇格2 true or false
    status.AdditionalAbility2_isOn = true;//昇格4 true or false
    status.AdditionalAbility3_isOn = true;//昇格6 true or false

}

void SilverWolf_Enhanced::applySkill(Enemy& target, BattleContext& ctx)
{
    if(RandomGen::getRandomFloat() < mTable.SilverWolf_Enhanced_SkillBaseRateTrajectoryTable.Get())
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
    if(target.isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_PHYSICAL_EMBEDDING; return true; }
    if(target.isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_FIRE_EMBEDDING; return true; }
    if(target.isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_ICE_EMBEDDING; return true; }
    if(target.isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_LIGHTNING_EMBEDDING; return true; }
    if(target.isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_WIND_EMBEDDING; return true; }
    if(target.isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_IMAGINARY_EMBEDDING; return true; }
    if(target.isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING)) { AppliedElement = DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ELEMENT_QUANTUM_EMBEDDING; return true; }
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
    buff.value = mTable.SilverWolf_Enhanced_SkillTrajectoryTable.Get();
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
    if(RandomGen::getRandomFloat() < mDamageCalc.DebuffHitRate_calc(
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
        buff.value = mTable.SilverWolf_Enhanced_SkillAllElementResDownTrajectoryTable.Get();
        buff.duration = 2; 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_SKILL_ALL_ELEMENT_RES_DOWN);
        target.addBuff(buff);
    }

   
}


void SilverWolf_Enhanced::applyUltDefDownDebuff(Enemy& target, BattleContext& ctx)
{   
    if(RandomGen::getRandomFloat() < mDamageCalc.DebuffHitRate_calc(
        mTable.SilverWolf_Enhanced_UltBaseRateTrajectoryTable.Get(), status.EffectHit, target.status.EffectRes, 0.0f)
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
        buff.value = mTable.SilverWolf_Enhanced_UltDefDownTrajectoryTable.Get();
        buff.duration = 3; 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_ULT_DEF_DOWN);
        target.addBuff(buff);
    }
}

//天賦
void SilverWolf_Enhanced::applyGift(Enemy& target, BattleContext& ctx)
{
    if(RandomGen::getRandomFloat() < mDamageCalc.DebuffHitRate_calc(
        mTable.SilverWolf_Enhanced_GiftBaseRateTrajectoryTable.Get(), status.EffectHit, target.status.EffectRes, 0.0f)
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
    buff.value = mTable.SilverWolf_Enhanced_GiftAtkDownTrajectoryTable.Get();
    buff.duration = status.AdditionalAbility1_isOn ? 4 : 3;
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
    buff.value = mTable.SilverWolf_Enhanced_GiftDefDownTrajectoryTable.Get();
    buff.duration = status.AdditionalAbility1_isOn ? 4 : 3;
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
    buff.value = mTable.SilverWolf_Enhanced_GiftSpdDownTrajectoryTable.Get();
    buff.duration = status.AdditionalAbility1_isOn ? 4 : 3;
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ENHANCED_GIFT_SPD_DOWN);
    target.addBuff(buff);
}

void SilverWolf_Enhanced::applyAdditional3()
{
    if(isBuffIdActive(DEBUFFID_SILVERWOLF_ENHANCED_ADDITIONAL3))
    {
        int stack = status.EffectHit / AddtionalAbility3_threshold;
        BuffEntry* buff = getBuff(DEBUFFID_SILVERWOLF_ENHANCED_ADDITIONAL3);
        if(!(stack == buff->stack))
        {
            removeBuffEffect(*buff);
            buff->stack = stack;
            buff->value = AdditionalAbility3_AtkBoostRate * stack;
            applyBuffEffect(*buff);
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
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);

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
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算　変更
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り 
        reductionToughness(target, 10.0f, ELEMENT_QUANTUM, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightcone->onLastBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, ctx, select);

    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}


void SilverWolf_Enhanced::useSkill(Enemy& target, BattleContext& ctx, int select)
{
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
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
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
        isCrit = isCritical();
        //ダメージ計算 変更
        dmg = mDamageCalc.Damage(this, &target, Skill, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;

        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
    }
    //靭性削り
    reductionToughness(target, 20.0f, ELEMENT_QUANTUM, ctx);
    //ログに記録
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        
    //ダメージを与える
    target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);

    //遺物の処理

    //光円錐の処理
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    applySkill(target, ctx);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

}

void SilverWolf_Enhanced::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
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
    lightcone->onFirstUltimatelightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);

    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "ultimate_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    else
    {

        //乱数生成の初期化
        isCrit = isCritical();
        //ダメージ計算 変更
        dmg = mDamageCalc.Damage(this, &target, Skill, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;
        
        //靭性削り
        reductionToughness(target, 20.0f, ELEMENT_QUANTUM, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "ultimate_total" );
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    //遺物の処理    

    //光円錐の処理
    lightcone->onLastUltimatelightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastUltimateCharacter(targetEnemies, ctx, select);
    applyUltDefDownDebuff(target, ctx);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}

void SilverWolf_Enhanced::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onBattleStart(BattleContext& ctx)
{
    if(status.AdditionalAbility2_isOn) gainEP(5.0f);
    if(status.AdditionalAbility3_isOn) applyAdditional3();
}

void SilverWolf_Enhanced::onAlive(BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onDead(BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onTurnStart(BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onMyTurnStart(BattleContext& ctx)
{
    if(status.AdditionalAbility2_isOn) gainEP(20.0f);
    if(status.AdditionalAbility3_isOn) applyAdditional3();
}

void SilverWolf_Enhanced::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void SilverWolf_Enhanced::onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf_Enhanced::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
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

void SilverWolf_Enhanced::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
}
