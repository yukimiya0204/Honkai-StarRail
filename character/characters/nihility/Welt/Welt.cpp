#include <cstdio>
#include <ctime>

#include "Welt.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\ActionPoints.h"
#include "..\..\..\..\battle\calcs\Calc.h"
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

}


void Welt::applySkillSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_SKILL_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getSkillSpdDownValue();
    buff.duration = mTable.getSkillSpdDownDuration(); 
    target.removeBuffByBuffId(DEBUFFID_WELT_SKILL_SPD_DOWN);
    target.addBuff(buff);
}

void Welt::applyUltImprisonedDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_IMPRISONED;
    buff.type = DEBUFF_IMPRISMONMENT;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.isImmobile = true;
    buff.value = 0;
    buff.duration = mTable.getUltImprisonedDuration(); 
    target.removeBuffByBuffId(DEBUFFID_WELT_IMPRISONED);
    target.addBuff(buff);
}

void Welt::applyUltSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_ULT_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getUltSpdDownValue();
    buff.duration = mTable.getUltSpdDownDuration(); 
    target.removeBuffByBuffId(DEBUFFID_WELT_ULT_SPD_DOWN);
    target.addBuff(buff);
}

void Welt::applyUltActionPointDebuff(Enemy& target, BattleContext& ctx)
{
    ActionPoints& ap = ctx.getActionPoints();
    TurnUnit* unit = ap.getSearchUnit(&target);
    if(unit)
    {
        ap.ActionPoints_minus_percent(unit, mTable.getUltActionPointDownTrajectoryMultiplier());
    }
}

void Welt::applyUltWeightlessDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_ULT_WEIGHTLESS;
    buff.type = BUFF_DEBUFF_MAX; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0;
    buff.duration = mTable.getUltWeightlessDuration(); 
    buff.ableCount = mTable.getUltWeightlessAbleCount();
    target.removeBuffByBuffId(DEBUFFID_WELT_ULT_WEIGHTLESS);
    target.addBuff(buff);
}

void Welt::applyGiftWeightlessSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_GIFT_WEIGHTLESS_SPD_DOWN;
    buff.type = DEBUFF_SPD_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getGiftWeightlessSpdDownValue();
    buff.duration = -1; 
    buff.durationType = DURATION_TYPE_FOREVER;
    target.removeBuffByBuffId(DEBUFFID_WELT_GIFT_WEIGHTLESS_SPD_DOWN);
    target.addBuff(buff);
}

void Welt::applyGiftWeightlessDefDownDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_WELT_GIFT_WEIGHTLESS_DEF_DOWN;
    buff.type = DEBUFF_DEF_DOWN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getGiftWeightlessDefDownValue();
    buff.duration = -1; 
    buff.durationType = DURATION_TYPE_FOREVER;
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
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        return dmg_total;
    }
}

void Welt::applyAdditional1GainEp(BattleContext& ctx)
{
    gainEP(mTable.getAdditional1EP());
}

float Welt::applyAdditional2AdditionalDmg(Enemy& target, BattleContext& ctx, std::string trajectoryType, float currentDmg)
{
    float dmg_total = 0.0f;
    float dmg = 0.0f;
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
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        return dmg_total;
    }
}

void Welt::applyAdditional3(BattleContext& ctx)
{
    if(status.EffectHit >= mTable.getAdditional3EffectHitLimit())
    {
        float changeEffectHitToAtk = status.EffectHit - mTable.getAdditional3EffectHitLimit();
        applyAdditional3Effect(changeEffectHitToAtk, ctx);
    }
}

void Welt::applyAdditional3Effect(float changeEffectHitToAtk, BattleContext& ctx)
{
    //ADDITIONAL3が適用されていなければ
    if(!isBuffIdActive(BUFFID_WELT_ADDITIONAL3) && changeEffectHitToAtk >= mTable.getAdditional3OverFlowStep())
    {
        int buffStack = changeEffectHitToAtk / mTable.getAdditional3OverFlowStep();
        if(buffStack > mTable.getAdditional3MaxStack()) buffStack = mTable.getAdditional3MaxStack();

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
        buff.value = mTable.getAdditional3AtkBoost() * buffStack;
        buff.duration = -1; 
        buff.stack = buffStack;
        buff.durationType = DURATION_TYPE_FOREVER;
        addBuff(buff);
    }
    else
    {
        BuffEntry* buff = getCharacterBuff(BUFFID_WELT_ADDITIONAL3);
        if(buff == nullptr)
        {
            printf("[Welt::applyAdditional3Effect] Buff not found.\n");
            return;
        }
        removeBuffEffect(*buff);
        int buffStack = changeEffectHitToAtk / mTable.getAdditional3OverFlowStep();
        if(buffStack <= 0)
        {
            removeBuffByBuffId(BUFFID_WELT_ADDITIONAL3);
        }
        else
        {
            if(buffStack > mTable.getAdditional3MaxStack()) buffStack = mTable.getAdditional3MaxStack();
            buff->value = mTable.getAdditional3AtkBoost() * buffStack;
            buff->stack = buffStack;
            applyBuffEffect(*buff);
        }
    }
}

void Welt::applyAdditional3GainEp(Enemy& target, BattleContext& ctx)
{
    gainEP(mTable.getAdditional3EP()); // 追加能力3のEP獲得処理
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
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
    //EPの追加
    gainEP(mTable.getBasicAttackEP());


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
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_IMAGINARY, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);

        //付加ダメージの処理
        dmg_total += applyAdditional2AdditionalDmg(target, ctx, "basic", dmg_total);
        if(target.isBuffTypeActive(DEBUFF_SPD_DOWN))
        {
            dmg_total += applyGiftWeightlessAdditionalDmg_calc(target, ctx, dmg_total);
        }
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

void Welt::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] スキル\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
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
    //EPの追加
    gainEP(mTable.getSkillEP());


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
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
        reductionToughness(target, mTable.getSkillReduction(), ELEMENT_IMAGINARY, ctx);

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );

        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        //付加ダメージの処理
        dmg_total += applyAdditional2AdditionalDmg(target, ctx, "skill", dmg_total);
        if(target.isBuffTypeActive(DEBUFF_SPD_DOWN))
        {
            dmg_total += applyGiftWeightlessAdditionalDmg_calc(target, ctx, dmg_total);
        }
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    //最初に狙った敵だけに対しての処理
    //遺物の処理
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    float roll = RandomGen::getRandomFloat();
    bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(mTable.getSkillSpdDownTrajectoryMultiplier(), status.EffectHit, target.status.effectRes, 0.0f));
    if(isDebuffHit)
    {
        applySkillSpdDownDebuff(target, ctx);
    }


    for(int i = 0; i < mTable.getSkillHitCount(); i++)
    {
        dmg_personal = 0.0f;
        // 乱数生成の初期化
        int idx = RandomGen::getRandomInt(0, enemies.size() - 1);
        Enemy* randomTarget = enemies[idx];
        if(std::find(targetEnemies.begin(), targetEnemies.end(), randomTarget) == targetEnemies.end())
        {
            targetEnemies.push_back(randomTarget);
        }

        lightcone->onFirstInspectEnemylightcone(ctx, randomTarget, id);
        if(!randomTarget->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(randomTarget), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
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
            reductionToughness(*randomTarget, mTable.getSkillReduction(), ELEMENT_IMAGINARY, ctx);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(randomTarget), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            lightcone->onCriticalHitlightcone(ctx, randomTarget, isCrit, id);

            //付加ダメージの処理
            dmg_personal += applyAdditional2AdditionalDmg(*randomTarget, ctx, "skill", dmg_personal);
            if(randomTarget->isBuffTypeActive(DEBUFF_SPD_DOWN))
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
        lightcone->onLastInspectEnemylightcone(ctx, randomTarget, id);
         //キャラの処理 
        float roll = RandomGen::getRandomFloat();
        bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(mTable.getSkillSpdDownTrajectoryMultiplier(), status.EffectHit, randomTarget->status.effectRes, 0.0f));
        if(isDebuffHit)
        {
            applySkillSpdDownDebuff(*randomTarget, ctx);
        } 
    }

    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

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
    bool isCrit = false;
    for(auto& enemy : enemies)
    {
        targetEnemies.push_back(enemy);
    }


    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimatelightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);
    //EPの消費と追加
    consumeEP();
    gainEP(mTable.getUltEP());
    applyAdditional3GainEp(target, ctx);
    

    for(auto& enemy : enemies)
    {
        dmg_personal = 0.0f;
        lightcone->onFirstInspectEnemylightcone(ctx, enemy, id);   

        if(!enemy->isTargetable())
        {
             //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
        else
        {
            for(int i = 0; i < mTable.getUltHitCount(); ++i)
            {
                
                //乱数生成の初期化
                isCrit = isCritical();
                // ダメージ計算
                dmg = mDamageCalc.Damage(this, enemy, Ultimate, i, isCrit, 0.0f, 0.0f, ctx);
                dmg_personal += dmg;

                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg), "CtoE", "ultimate" );

                lightcone->onCriticalHitlightcone(ctx, enemy, isCrit, id);
            }

            //ログに記録
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            //付加ダメージの処理
            if(enemy->isBuffTypeActive(DEBUFF_SPD_DOWN))
            {
                dmg_personal += applyGiftWeightlessAdditionalDmg_calc(*enemy, ctx, dmg_personal);
            }
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
            
            dmg_total += dmg_personal;
            //敵1体に対しての処理
            //遺物の処理
            //光遺物の処理
            lightcone->onLastInspectEnemylightcone(ctx, enemy, id);
            //キャラの処理
            
        }
    }

    //すべての敵の処理が終了した
    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimatelightcone(ctx, targetEnemies, select, id);
    //キャラの処理  
    onLastUltimateCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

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

void Welt::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Welt::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Welt::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
    applyAdditional1(targets, source, ctx);
}

void Welt::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    for(auto enemy : targets)
    {
        float roll = RandomGen::getRandomFloat();
        bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(mTable.getUltBaseRate(), status.EffectHit, enemy->status.effectRes, enemy->status.entanglement_RES));

        if(isDebuffHit)
        {
            // デバフが命中した場合の処理をここに記述
            applyUltImprisonedDebuff(*enemy, ctx);
            applyUltSpdDownDebuff(*enemy, ctx);
            applyUltActionPointDebuff(*enemy, ctx);
        }
        applyUltWeightlessDebuff(*enemy, ctx);
    }
}

void Welt::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Welt::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void Welt::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Welt::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Welt::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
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
        ap.ActionPoints_minus_percent(unit, mTable.getUltActionPointDownRate());
    }
    
}


void Welt::applyAdditional1(std::vector<Enemy*>& target, Character& character, BattleContext& ctx)
{

    for(auto& enemy : target)
    {
        if(enemy->isBuffIdActive(DEBUFFID_WELT_ULT_WEIGHTLESS))
        {    
            // 追加能力1の処理をここに実装
            if(!character.isBuffIdActive(BUFFID_WELT_ADDITIONAL1))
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
                buff.value = mTable.getAdditional1Value() * buff.stack;
                buff.duration = mTable.getAdditional1Duration();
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
                        buff.duration = mTable.getAdditional1Duration();
                        if(buff.stack <= mTable.getAdditional1MaxStack()) buff.value = mTable.getAdditional1Value() * buff.stack;
                        applyBuffEffect(buff);
                    }
                }
            }
            targetEnemies.clear();
            return;
        }
    }
}
