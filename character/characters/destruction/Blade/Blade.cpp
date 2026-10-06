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
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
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


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    BasicAttackHitCount = 2;
    BasicAttackHitCount = 2;
    SkillHitCount = 3;
    FollowUpHitCount = 3;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

    basicHpConsumeRate = 0.10f;
    skillHpConsumeRate = 0.30f;
    ultHpConsumeRate = 0.50f;

    isHellscape = false;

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
    lightCone->onFirstBasicLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onBasicAttackStart(targetEnemies, ctx, select);
        }
    }
    gainEP(20.0f);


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
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = mTable.Blade_BasicTrajectoryTable.Get() * 0.50f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = mTable.Blade_BasicTrajectoryTable.Get() * 0.50f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
        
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
            //ダメージ計算　
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.MaxHp, basicTrajectry, 0.0f),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Basic_DMG_Taken),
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
            target.reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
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

void Blade::useEnhancedBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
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

    gainEP(10.0f);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstBasicLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    //キャラの処理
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
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = 0.0f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = 0.0f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
        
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

            //ダメージ計算 変更
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.MaxHp, basicTrajectry, 0.0f),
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
                target.reduceToughness(ctx, 20.0f, ELEMENT_FIRE, id);
            }

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);

    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //キャラの処理

    for(Enemy* enemy : adjacentEnemies)
    {
        dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_personal), "CtoE", "basic_total" );
            //ダメージを与える
            target.takeDamage(static_cast<int>(dmg_personal), this, "basic_total", ctx);
        }
        else
        {
            for(int i = 0; i < BasicAttackHitCount; i++)
            {
                switch(i)
                {
                    case 0: {basicTrajectry = 0.0f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                    case 1: {basicTrajectry = 0.0f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
            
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

                //ダメージ計算 変更
                dmg = d.Damage_calc
                (
                    d.BaseDmg_calc(status.MaxHp, basicTrajectry, 0.0f),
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
                dmg_personal += dmg;

                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );

                lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
            }

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_personal), "CtoE", "basic_personal" );
            
            //靭性削り
            if(!target.isToughnessBreak())
            {
                target.reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
            }

            enemy->takeDamage(static_cast<int>(dmg_personal), this, "basic_personal", ctx);
        }
    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastBasicLightCone(ctx, targetEnemies, select);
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

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstFollowUpAttackLightCone(ctx, targetEnemies, -1);
    //キャラの処理
    
    gainEP(20.0f);

    Damage d;
    printf("[%s] 通常攻撃\n", status.name.c_str());

    
    for(Enemy* enemy : enemies)
    {
        lightCone->onFirstInspectEnemyLightCone(ctx, enemy);
        dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "followUp_total" );

            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "followUp_total", ctx);
        }
        else
        {
            for(int i = 0; i < FollowUpHitCount; i++)
            {
                switch(i)
                {
                    case 0: {folloUpTrajectory = mTable.Blade_BasicTrajectoryTable.Get() * 0.33f;  printf("folloUpTrajectory0%.3f\n", folloUpTrajectory); break;}
                    case 1: {folloUpTrajectory = mTable.Blade_BasicTrajectoryTable.Get() * 0.33f;  printf("folloUpTrajectory1%.3f\n", folloUpTrajectory); break;}
                    case 2: {folloUpTrajectory = mTable.Blade_BasicTrajectoryTable.Get() * 0.34f;  printf("folloUpTrajectory2%.3f\n", folloUpTrajectory); break;}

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
                //ダメージ計算　
                dmg = d.Damage_calc
                (
                    d.BaseDmg_calc(status.MaxHp, folloUpTrajectory, 0.0f),
                    d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                    d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Basic_DMG_Boost),
                    d.WeakMultiplier(status.Weaken),
                    d.DamageCalc_defMultiplier(enemy->status.Level,
                    status.Level, enemy->status.Def, 0.0f, status.def_Ignore),
                    d.AttributeRes_calc(enemy->status.Fire_RES, status.Fire_RES_PEN),
                    d.DMGTaken_calc(status.Fire_DMG_Taken, status.Basic_DMG_Taken),
                    d.DMG_Mitigation_Multiplier(enemy->buffs),
                    d.BreakMulti_calc(enemy->status.Toughness),
                    &enemy->getStatus()
                );

                dmg_total += dmg;
                dmg_personal += dmg;

                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
                lightCone->onCriticalHitLightCone(ctx, enemy, isCrit);
            }

            //靭性削り 
            if(!enemy->isToughnessBreak())
            {
                enemy->reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
            }
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "followUp_total" );

            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "followUp_total", ctx);
        }   
        lightCone->onLastInspectEnemyLightCone(ctx, enemy);
    }
    //遺物の処理
    //光円錐の処理
    lightCone->onLastFollowUpAttackLightCone(ctx, targetEnemies, -1);
    //キャラの処理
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
    buff.value = 0.0f;
    buff.duration = 3; 
    buff.durationType = DURATION_TYPE_TURN;

    addBuff(buff);
    isHellscape = true;
    remainingExtraTurn++;
    oneMore = true;
}



void Blade::applyUltHpClear()
{
    if(AdditionalAbility1_isOn)
    {
        ultHpAmount *= 0.5f;
    }
    else
    {
        ultHpAmount = 0.0f;
    }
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
}

float Blade::applyEpAdditional3()
{
    return 0.0f;
}

void Blade::applyGiftDmgBoostAdditional3()
{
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
    Damage d;
    printf("[%s] 戦闘スキル\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Character*> targetCharacters;
    targetCharacters.push_back(this);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstSkillBuffLightCone(ctx, targetCharacters, select);
    //キャラの処理
    applyHpConsume(skillHpConsumeRate);
    applySkillDmgBoostBuff();
    //アグロ上げる
    

    //遺物の処理
    //光円錐の処理
    lightCone->onLastSkillBuffLightCone(ctx, targetCharacters, select);  
    //キャラの処理

    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Blade::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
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
    lightCone->onFirstUltimateLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onUltimateStart(targetEnemies, ctx, select);
        }
    }
    applyUltHalfHp();

    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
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
            d.BaseDmg_calc(status.RealAtk, 0.0f, d.BaseDmg_Additive_calc(this, ctx, &target, "ult"))
            + d.BaseDmg_calc(status.MaxHp, 0.0f, d.BaseDmg_Additive_calc(this, ctx, &target, "ult"))
            + d.BaseDmg_calc(ultHpAmount, 0.0f, d.BaseDmg_Additive_calc(this, ctx, &target, "ult")),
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
            target.reduceToughness(ctx, 20.0f, ELEMENT_FIRE, id);
        }

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "ult_total" );
        
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }

    //遺物の処理    
    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //キャラの処理

    for(auto& enemy : adjacentEnemies)
    {
        dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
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
                d.BaseDmg_calc(status.RealAtk, 0.0f, d.BaseDmg_Additive_calc(this, ctx, enemy, "ult"))
                + d.BaseDmg_calc(status.MaxHp, 0.0f, d.BaseDmg_Additive_calc(this, ctx, enemy, "ult"))
                + d.BaseDmg_calc(ultHpAmount, 0.0f, d.BaseDmg_Additive_calc(this, ctx, enemy, "ult")),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(enemy->status.Level,
                status.Level,  enemy->status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(enemy->status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(enemy->status.Toughness),
                &enemy->getStatus()
            );

            dmg_total += dmg;
            dmg_personal = dmg;
            
            //靭性削り
            if(!enemy->isToughnessBreak())
            {
                enemy->reduceToughness(ctx, 20.0f, ELEMENT_FIRE, id);
            }

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
            
            lightCone->onCriticalHitLightCone(ctx, enemy, isCrit);
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastUltimateLightCone(ctx, targetEnemies, select);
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
    resetEnemyFirstToughness(ctx);
    
}

void Blade::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}


void Blade::onBattleStart(BattleContext& ctx)
{
}

void Blade::onAlive(BattleContext& ctx)
{
}

void Blade::onDead(BattleContext& ctx)
{
}

void Blade::onTurnStart(BattleContext& ctx)
{
    if(!isBuffActive(BUFFID_BLADE_HELLSCAPE_DMG_BOOST) && isHellscape) isHellscape = false;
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
}

void Blade::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Blade::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Blade::onHealStart(Character& target, BattleContext& ctx)
{
}

void Blade::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Blade::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Blade::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Blade::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Blade::onOutSiderHealEnd(Character& target, BattleContext& ctx)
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

void Blade::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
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



