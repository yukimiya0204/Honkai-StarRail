#include <cstdio>
#include <ctime>


#include "SilverWolf.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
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
    mDamageCalc.SetTable(&mTable);

}

void SilverWolf::applySkill(Enemy& target, BattleContext& ctx)
{
    if(RandomGen::getRandomFloat() < mTable.getSkillBaseRateTrajectoryMultiplier())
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

Element SilverWolf::getElementFromBuffId(BuffId buffId)
{
    switch(buffId)
    {
        case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING:
            return ELEMENT_PHYSICAL;
        case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING:
            return ELEMENT_FIRE;
        case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING:
            return ELEMENT_ICE;
        case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING:
            return ELEMENT_LIGHTNING;
        case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING:
            return ELEMENT_WIND;
        case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING:
            return ELEMENT_IMAGINARY;
        case DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING:
            return ELEMENT_QUANTUM;
        default: return ELEMENT_MAX;
    }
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

bool SilverWolf::isElementDebuffApplied(Enemy* target)
{
    if(target == nullptr) return false;
    if(target->isBuffIdActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING)) { appliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_PHYSICAL_EMBEDDING; return true; }
    if(target->isBuffIdActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING)) { appliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_FIRE_EMBEDDING; return true; }
    if(target->isBuffIdActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING)) { appliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_ICE_EMBEDDING; return true; }
    if(target->isBuffIdActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING)) { appliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_LIGHTNING_EMBEDDING; return true; }
    if(target->isBuffIdActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING)) { appliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_WIND_EMBEDDING; return true; }
    if(target->isBuffIdActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING)) { appliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_IMAGINARY_EMBEDDING; return true; }
    if(target->isBuffIdActive(DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING)) { appliedElement = DEBUFFID_SILVERWOLF_SKILL_ELEMENT_QUANTUM_EMBEDDING; return true; }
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
        if(target.weakList[i] == element && appliedElement != getElementToBuffId(element))
        {
            return;
        }
    }

    if(isElementDebuffApplied(&target))
    {
        removeAppliedElementDebuff(target, appliedElement); //弱点を取り除く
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
    buff.value = 0.20f;
    buff.duration = 3; 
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
    if(RandomGen::getRandomFloat() < mDamageCalc.DebuffHitRate_calc(
        mTable.getSkillAllElementResDebuffBaseRate(), status.EffectHit, target.status.effectRes, 0.0f)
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
        buff.value = mTable.getSkillAllElementResDownTrajectoryMultiplier();
        buff.duration = mTable.getSkillAllElementResDebuffDuration(); 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_SKILL_ALL_ELEMENT_RES_DOWN);
        target.addBuff(buff);
    }

   
}


void SilverWolf::applyUltDefDownDebuff(Enemy& target, BattleContext& ctx)
{   
    if(RandomGen::getRandomFloat() < mDamageCalc.DebuffHitRate_calc(
        mTable.getUltBaseRateTrajectoryMultiplier(), status.EffectHit, target.status.effectRes, 0.0f)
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
        buff.value = mTable.getUltDefDownTrajectoryMultiplier();
        buff.duration = mTable.getUltDefDownDebuffDuration(); 
        buff.ableCount = -1;

        target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_ULT_DEF_DOWN);
        target.addBuff(buff);
    }
}

//天賦
void SilverWolf::applyGift(Enemy& target, BattleContext& ctx)
{
    if(RandomGen::getRandomFloat() < mDamageCalc.DebuffHitRate_calc(
        mTable.getGiftBaseRateTrajectoryMultiplier(), status.EffectHit, target.status.effectRes, 0.0f)
    )
    {
        int rand = RandomGen::getRandomInt(DEBUFF_GIFT_ATK_DOWN, DEBUFF_GIFT_SPD_DOWN + 1);
        switch(rand)
        {
            case DEBUFF_GIFT_ATK_DOWN:
                applyGiftAtkDownDebuff(target, ctx);
                break;
            case DEBUFF_GIFT_DEF_DOWN:
                applyGiftDefDownDebuff(target, ctx);
                break;
            case DEBUFF_GIFT_SPD_DOWN:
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
    buff.value = mTable.getGiftAtkDownTrajectoryMultiplier();
    buff.duration = status.additionalAbility1_isOn ? 
    mTable.getGiftAtkDownDebuffDuration_On() : mTable.getGiftAtkDownDebuffDuration_Off();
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
    buff.value = mTable.getGiftDefDownTrajectoryMultiplier();
    buff.duration = status.additionalAbility1_isOn ? 
    mTable.getGiftDefDownDebuffDuration_On() : mTable.getGiftDefDownDebuffDuration_Off();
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
    buff.value = mTable.getGiftSpdDownTrajectoryMultiplier();
    buff.duration = status.additionalAbility1_isOn ? 
    mTable.getGiftSpdDownDebuffDuration_On() : mTable.getGiftSpdDownDebuffDuration_Off();
    buff.ableCount = -1;

    target.removeBuffByBuffId(DEBUFFID_SILVERWOLF_GIFT_SPD_DOWN);
    target.addBuff(buff);
}

void SilverWolf::applyAdditional3()
{
    if(isBuffIdActive(DEBUFFID_SILVERWOLF_ADDITIONAL3))
    {
        int stack = status.EffectHit / mTable.getAdditional3Threshold();
        if(stack > mTable.getAdditional3MaxStack()) stack = mTable.getAdditional3MaxStack();
        
        BuffEntry* buff = getCharacterBuff(DEBUFFID_SILVERWOLF_ADDITIONAL3);
        if(!(stack == buff->stack))
        {
            removeBuffEffect(*buff);
            buff->stack = stack;
            buff->value = mTable.getAdditional3BaseValue() * stack;
            applyBuffEffect(*buff);
        }
    }
    else
    {
        BuffEntry buff = {};
        buff.sourceId = id; 
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = DEBUFFID_SILVERWOLF_ADDITIONAL3;
        buff.type = BUFF_ATK_UP; 
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.stack = status.EffectHit / mTable.getAdditional3Threshold();
        buff.value = mTable.getAdditional3BaseValue() * buff.stack;
        buff.duration = -1; 
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;

        addBuff(buff);
    }
}

void SilverWolf::applyAdditional1(Enemy& target, BattleContext& ctx)
{
    if(RandomGen::getRandomFloat() < mDamageCalc.DebuffHitRate_calc(
        mTable.getAdditional1BaseRate(), status.EffectHit, target.status.effectRes, 0.0f)
    )
    {
        int rand = RandomGen::getRandomInt(DEBUFF_GIFT_ATK_DOWN, DEBUFF_GIFT_SPD_DOWN + 1);
        switch(rand)
        {
            case DEBUFF_GIFT_ATK_DOWN:
                applyGiftAtkDownDebuff(target, ctx);
                break;
            case DEBUFF_GIFT_DEF_DOWN:
                applyGiftDefDownDebuff(target, ctx);
                break;
            case DEBUFF_GIFT_SPD_DOWN:
                applyGiftSpdDownDebuff(target, ctx);
                break;
            default: break;
        }
    }
}

SilverWolf::~SilverWolf()
{
    //何もしない
}




void SilverWolf::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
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
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);

    //EPの追加
    gainEP(mTable.getBasicAttackEP());

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getBasicAttackHitCount(); i++)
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
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_QUANTUM, ctx);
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
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}


void SilverWolf::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 戦闘スキル\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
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
    gainEP(mTable.getSkillEP());

    

    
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
    reductionToughness(target, mTable.getSkillReduction(), ELEMENT_QUANTUM, ctx);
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

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

}

void SilverWolf::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void SilverWolf::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 奥義：\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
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
    gainEP(mTable.getUltEP());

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
        dmg = mDamageCalc.Damage(this, &target, Ultimate, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;
        
        //靭性削り
        reductionToughness(target, mTable.getUltReduction(), ELEMENT_QUANTUM, ctx);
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

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}

void SilverWolf::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void SilverWolf::onBattleStart(BattleContext& ctx)
{
    if(status.additionalAbility2_isOn) gainEP(mTable.getAdditional2BattleStartEP());
    if(status.additionalAbility3_isOn) applyAdditional3();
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
    if(status.additionalAbility2_isOn) gainEP(mTable.getAdditional2TurnStartEP());
    if(status.additionalAbility3_isOn) applyAdditional3();
}

void SilverWolf::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
    for(auto& target : targets) {
        if(target->isFirstToughnessBreak()) applyAdditional1(*target, ctx);
    }
}

void SilverWolf::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void SilverWolf::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void SilverWolf::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void SilverWolf::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void SilverWolf::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void SilverWolf::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    Enemy* target = ctx.getEnemyById(id, enemy_id);
    if(isElementDebuffApplied(target))
    {
        removeAppliedElementDebuff(*target, appliedElement);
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
            applyElementDebuff(*selectedEliteEnemy, ctx, getElementFromBuffId(appliedElement));
        }
        else
        {
            int randomIndex = RandomGen::getRandomInt(0, enemies.size() - 1);
            Enemy* selectedEnemy = enemies[randomIndex];
            applyElementDebuff(*selectedEnemy, ctx, getElementFromBuffId(appliedElement));
        }
    }
}
