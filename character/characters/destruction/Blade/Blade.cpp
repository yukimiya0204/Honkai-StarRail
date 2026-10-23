/*
通常攻撃
    自身のHpを最大Hp10％消費して敵単体にダメージを与える。
    無限剣樹状態でのこの技での残りHPが０になるとき、確実に１残る。　この通常攻撃はSPを追加しない。
    （ＳＰを－１すること）
戦闘スキル
    自身のHpを最大Hp30%消費して特殊モード（無限剣樹）に入る。
    このとき戦闘スキルは発動できない。与ダメージup。通常攻撃が強化される。
    ３ターン継続
    敵に攻撃される確率が上がる。
    ＨＰが０になるとき１になる。
    また、戦闘スキルを発動したときこのターンは終了せずもう一度行動する。
必殺技
    自身の残りHPを最大HPの５０％にし、敵単体に最大ＨＰと戦闘中に失ったＨＰ
    の合計を参照して基礎ダメージを求める。
    隣接する敵にもダメージを与える。
    戦闘中に失ったＨｐの累計値は自身の最大ＨＰ９０％を超えない。必殺技を発動した後にリセットされる。
天賦
    ダメージを受けるまたは、ＨＰを消費したときにチャージを１獲得し、最大５層
    チャージが５層たまったときに敵全体に追加攻撃を１回行う。
    自身の最大ＨＰ25%分のＨＰを回復する。チャージをすべて消費する。

共通の関数
    自身のＨＰを指定％消費する関数
通常攻撃
    useBasicAttack関数
    ｈｐ１０％消費
    (spを１消費)
戦闘スキル
    useSkillToCharacter関数
    ｈｐ３０%消費
    与ダメージup関数
    hpclamp
必殺技

天賦
追加能力１
    必殺技でクリアされる値が半分になる
追加能力２
    healingBoost+20%
    回復した値の25%分がultの累計値に加算される
追加能力３
    天賦だけの追加攻撃+20%
    追加攻撃のep回復+ 15.0f    
*/
#include <cstdio>
#include <ctime>


#include "Blade.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"

Blade::Blade()
{
    //Character基底クラスのメンバを設定
    
    status.name = "Blade";
    id   = JsonLoader::nameToId(status.name);
    printf("[Blade コンストラクタ]id : %d\n", id);
    element = ELEMENT_FIRE;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);
    loadPrameters();

    isHellscape = false;
}

float Blade::getUltHpClearRate()
{
    return status.AdditionalAbility1_isOn ? mTable.getUltHpClearRate_On() : mTable.getUltHpClearRate_Off();
}

void Blade::loadPrameters()
{
    basicAttackEP = mTable.getBasicAttackEP();
    enhancedBasicAttackEP = mTable.getEnhancedBasicAttackEP();
    basicAttackHitCount = mTable.getBasicAttackHitCount();
    enhancedBasicHitCount = mTable.getEnhancedBasicHitCount();
    basicAttackReduction = mTable.getBasicAttackReduction();
    enhancedBasicAttackReduction_Main = mTable.getEnhancedBasicAttackReduction_Main();
    enhancedBasicAttackReduction_Adjacent = mTable.getEnhancedBasicAttackReduction_Adjacent();
    basicHpConsumeRate = mTable.getBasicHpConsumeRate();
    skillDmgBoostBuffDuration = mTable.getSkillDmgBoostBuffDuration();
    skillEP = mTable.getSkillEP();
    skillHitCount = mTable.getSkillHitCount();
    skillHpConsumeRate = mTable.getSkillHpConsumeRate();
    ultEP = mTable.getUltEP();
    ultReduction = mTable.getUltReduction();
    giftMaxStack = mTable.getGiftMaxStack();
    giftResetStack = mTable.getGiftResetStack();
    followUpEP = mTable.getFollowUpEP();
    followUpHitCount = mTable.getFollowUpHitCount();
    followUpReduction = mTable.getFollowUpReduction();
    ultHpMaxRate = mTable.getUltHpMaxRate();
    ultHpConsumeRate = mTable.getUltHpConsumeRate();
    ultHpClearRate = getUltHpClearRate();
    followUpHpHealRate = mTable.getFollowUpHpHealRate();
    additional2HpBoost = mTable.getAdditional2HpBoost();
    additional2HealedHp = mTable.getAdditional2HealedHp();
    additional3FollowUpBoost = mTable.getAdditional3FollowUpBoost();
    additional3Ep = mTable.getAdditional3Ep();
}

Blade::~Blade()
{
    //何もしない
}

void Blade::applyHpConsume(float rate)
{
    float consumeAmount = status.MaxHp * rate;
    status.CurrentHp -= static_cast<int>(consumeAmount);
    applyHpPlus(consumeAmount);
    if(status.CurrentHp < 0) status.CurrentHp = 1;
    if(canStack) 
    {
        giftStack++; 
        canStack = false;
    }

    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(this), false, static_cast<int>(consumeAmount), "CtoC", "hp_consume" );
}

void Blade::applyHpPlus(float amount)
{
    ultHpAmount += amount;
    if(ultHpAmount > status.MaxHp) ultHpAmount = status.MaxHp;
}

void Blade::useNormalBasicAttack(Enemy& target, BattleContext& ctx, int select)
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
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
    gainEP(basicAttackEP);


    printf("[%s] 通常攻撃\n", status.name.c_str());

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < basicAttackHitCount; i++)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算　
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り 
        reductionToughness(target, basicAttackReduction, ELEMENT_FIRE, ctx);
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

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Blade::useEnhancedBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 通常こうげき：\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Enemy*> adjacentEnemies = ctx.getAdjacentTargets(&target, select);
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    float basicTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    targetEnemies.insert(targetEnemies.end(), adjacentEnemies.begin(), adjacentEnemies.end());

    gainEP(enhancedBasicAttackEP);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
    applyHpConsume(basicHpConsumeRate);
    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_personal), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_personal), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < enhancedBasicHitCount; i++)
        {
            //乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算 変更
            dmg = mDamageCalc.Damage(this, &target, EnhancedBasic, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, enhancedBasicAttackReduction_Main, ELEMENT_FIRE, ctx);
        //ログに記録
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理

    for(Enemy* enemy : adjacentEnemies)
    {
        dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(enemy)), false, static_cast<int>(dmg_personal), "CtoE", "basic_total" );
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "basic_total", ctx);
        }
        else
        {
            for(int i = 0; i < enhancedBasicHitCount; i++)
            {
               
                //乱数生成の初期化
                isCrit = isCritical();
                //ダメージ計算 変更
                dmg = mDamageCalc.Damage(this, enemy, EnhancedBasic_Adjacent, i, isCrit, 0.0f, 0.0f, ctx);
                dmg_total += dmg;
                dmg_personal += dmg;

                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
                lightcone->onCriticalHitlightcone(ctx, enemy, isCrit, id);
            }

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg_personal), "CtoE", "basic_total" );
            
            //靭性削り
            reductionToughness(*enemy, enhancedBasicAttackReduction_Adjacent, ELEMENT_FIRE, ctx);
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "basic_personal", ctx);
        }
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastBasiclightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}

void Blade::useFollowUpAttack(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    float folloUpTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.insert(targetEnemies.end(), enemies.begin(), enemies.end());

    gainEP(followUpEP);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstFollowUpAttacklightcone(ctx, targetEnemies, -1, id);
    //キャラの処理
    onFirstFollowUpAttackCharacter(targetEnemies, ctx, -1);
    applyEpAdditional3();

    printf("[%s] 追加攻撃\n", status.name.c_str());
    
    for(Enemy* enemy : enemies)
    {
        lightcone->onFirstInspectEnemylightcone(ctx, enemy, id);
        dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "follow-up_total" );
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "followUp_total", ctx);
        }
        else
        {
            for(int i = 0; i < followUpHitCount; i++)
            {
                // 乱数生成の初期化
                isCrit = isCritical();
                //ダメージ計算　
                dmg = mDamageCalc.Damage(this, enemy, FollowUp, i, isCrit, 0.0f, 0.0f, ctx);
                dmg_total += dmg;
                dmg_personal += dmg;

                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
                lightcone->onCriticalHitlightcone(ctx, enemy, isCrit, id);
            }

            //靭性削り 
            reductionToughness(*enemy, followUpReduction, ELEMENT_FIRE, ctx);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "follow-up_total" );
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "followUp_total", ctx);
        }   
        lightcone->onLastInspectEnemylightcone(ctx, enemy, id);
    }
    //遺物の処理
    //光円錐の処理
    lightcone->onLastFollowUpAttacklightcone(ctx, targetEnemies, -1, id);
    //キャラの処理
    onLastFollowUpAttackCharacter(targetEnemies, ctx, -1);
    giftStack = 0;
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Blade::applySkillDmgBoostBuff()
{
    BuffEntry buff = {};
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_BLADE_HELLSCAPE_DMG_BOOST;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.Blade_SkillTrajectoryTable.Get();
    buff.duration = skillDmgBoostBuffDuration; 
    buff.durationType = DURATION_TYPE_TURN;

    addBuff(buff);
    isHellscape = true;
    remainingExtraTurn++;
    oneMore = true;
}



void Blade::applyUltHpClear()
{
    ultHpAmount *= ultHpClearRate;
}

void Blade::applyUltHalfHp()
{
    if(status.CurrentHp > status.MaxHp * ultHpConsumeRate)
    {
        float excessHp = status.CurrentHp - (status.MaxHp * ultHpConsumeRate);
        status.CurrentHp -= excessHp;
        applyHpPlus(excessHp);
    }
        
}

void Blade::applyAdditional2()
{
    if(status.AdditionalAbility2_isOn)
    {
        status.inComingHealingBoost += additional2HpBoost;
    }
}

void Blade::applyEpAdditional3()
{
    if(status.AdditionalAbility3_isOn)
    {
        gainEP(additional3Ep);
    }
}



void Blade::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    if(isHellscape)
    {
        onHellscapeBasicAttack(target, ctx, select);
    }
    else
    {
        useNormalBasicAttack(target, ctx, select);
    }
}

void Blade::useSkill(Enemy& target, BattleContext& ctx, int select)
{
}

void Blade::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    printf("[%s] 戦闘スキル\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Character*> targetCharacters;
    targetCharacters.push_back(this);

    gainEP(skillEP);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkillBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onFirstSkillBuffCharacter(targetCharacters, ctx, select);
    applyHpConsume(skillHpConsumeRate);
    applySkillDmgBoostBuff();
    //アグロ上げる
    

    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkillBufflightcone(ctx, targetCharacters, select, id);  
    //キャラの処理
    onLastSkillBuffCharacter(targetCharacters, ctx, select);

    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Blade::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 奥義：\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Enemy*> adjacentEnemies;
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    adjacentEnemies = ctx.getAdjacentTargets(&target, select);
    targetEnemies.insert(targetEnemies.end(), adjacentEnemies.begin(), adjacentEnemies.end());

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimatelightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);
    applyUltHalfHp();

    //EPの消費と追加
    consumeEP();
    gainEP(ultEP);

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
    }
    else
    {
        //乱数生成の初期化
        isCrit = isCritical();

        //ダメージ計算 変更
        dmg = mDamageCalc.Damage(this, &target, Ultimate, -1, isCrit, ultHpAmount, 0.0f, ctx);
        dmg_total += dmg;
        
        //靭性削り
        reductionToughness(target, ultReduction, ELEMENT_FIRE, ctx);

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "ultimate_total" );
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }

    //遺物の処理    
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理

    for(auto& enemy : adjacentEnemies)
    {
        dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
        else
        {

            //乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算 変更
            dmg = mDamageCalc.Damage(this, enemy, Ultimate, -1, isCrit, ultHpAmount, 0.0f, ctx);
            dmg_total += dmg;
            dmg_personal = dmg;
            
            //靭性削り
            reductionToughness(*enemy, ultReduction, ELEMENT_FIRE, ctx);

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            lightcone->onCriticalHitlightcone(ctx, enemy, isCrit, id);
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimatelightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastUltimateCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}

void Blade::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}


void Blade::onBattleStart(BattleContext& ctx)
{
    applyAdditional2();
}

void Blade::onAlive(BattleContext& ctx)
{
}

void Blade::onDead(BattleContext& ctx)
{
}

void Blade::onTurnStart(BattleContext& ctx)
{
    if(!isBuffIdActive(BUFFID_BLADE_HELLSCAPE_DMG_BOOST) && isHellscape) isHellscape = false;
}

void Blade::onMyTurnStart(BattleContext& ctx)
{
}

void Blade::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Blade::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Blade::onInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Blade::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Blade::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    applyUltHpClear();
}

void Blade::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{  
}

void Blade::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
     int heal = status.MaxHp * followUpHpHealRate;
    status.CurrentHp += heal;
    Status_ClampHp(&status);

    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(this), false, heal, "CtoC", "heal");
}

void Blade::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    printf("Follow-up attack ended. Gift stack reset [%d -> %d].\n", giftStack, mTable.getGiftResetStack());
    giftStack = mTable.getGiftResetStack();
}

void Blade::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Blade::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Blade::onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
    additional2CurrentHp = status.CurrentHp;
}

void Blade::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
    float ultHpAmount = (additional2CurrentHp - status.CurrentHp) * ultHpClearRate;
    applyHpPlus(ultHpAmount);
}

void Blade::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
    giftStack++;
    canStack = true;

    if(giftStack > giftMaxStack) 
    {
        useFollowUpAttack(ctx);
    }
}

void Blade::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Blade::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    //遺物の処理
    //光円錐の処理
    //キャラの処理

    if(dmg < 0) dmg = 0;

    //ダメージを受ける
    status.CurrentHp -= dmg;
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
    onTakeDamaged(*ctx.getEnemyById(id, enemy_id), ctx, 0);             // 反撃処理を行う
    //光円錐の処理
    //遺物の処理
}

void Blade::onHellscapeBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    useEnhancedBasicAttack(target, ctx, select);
}

