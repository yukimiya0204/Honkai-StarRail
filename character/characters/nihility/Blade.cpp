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
#include "../../../battle/BattleLog.h"
#include "../../../common/DoTCalc.h"
#include "../../../battle/DamageCalc.h"
#include "../../../battle/BattleSimulator.h"
#include "../../../loader/JsonLoader.h"
#include "../../../battle/BattleContext.h"

Blade::Blade()
{
    //Character基底クラスのメンバを設定
    
    name = "Blade";
    id   = JsonLoader::nameToId(name);
    printf("[Blade コンストラクタ]id : %d\n", id);
    element = ELEMENT_LIGHTNING;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 2; //1~ 7
    SkillTrajectory = 4;//1~ 12
    UltTrajectory = 4;//1~ 12
    GiftTrajectory = 5;//1~ 12

    BasicAttackHitCount = 2;
    BasicAttackHitCount = 2;
    SkillHitCount = 3;
    FollowUpHitCount = 6;
    GiftMaxHitCount = 2;
    GiftCurrentHitCount = 0;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

}

Blade::~Blade()
{
    //何もしない
}

float Blade::BasicTrajectoryTable() const 
{
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}


float Blade::GiftTrajectoryTable() const
{
    return 0.0f;
}

void Blade::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    if(isHellscape)
    {
        useEnhancedBasicAttack(target, ctx, select);
    }
    else
    {
        useNormalBasicAttack(target, ctx, select);
    }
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
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.50f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.50f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
        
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
                d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Lightning_RES, status.Lightning_RES_PEN),
                d.DMGTaken_calc(status.Lightning_DMG_Taken, status.Basic_DMG_Taken),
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
                lightCone->onWarmerCriticalHit(ctx, &target);
            }
        }
        //靭性削り 
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_WIND, id);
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

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }    
}

void Blade::useEnhancedBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    //隣接するてきにも
}


void Blade::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Enemy*> AdjacentTargets = ctx.getAdjacentTargets(&target, std::find(enemies.begin(), enemies.end(), &target) - enemies.begin());
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;

    targetEnemies.insert(targetEnemies.end(), AdjacentTargets.begin(), AdjacentTargets.end());
    targetEnemies.push_back(&target);
    

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstSkillLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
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
        for(int i = 0; i < SkillHitCount; i++)
        {
            switch(i)
            {
                case 0: {skillTrajectry = SkillTrajectoryTable() * 0.20f; break;}
                case 1: {skillTrajectry = SkillTrajectoryTable() * 0.30f; break;}
                case 2: {skillTrajectry = SkillTrajectoryTable() * 0.50f; break;}
                default: {skillTrajectry = 0.0f; break;}
            }

            float roll = RandomGen::getRandomFloat();
            isCrit = false;
            if(roll < status.CritRate)
            {
                isCrit = true;
                if(!isCritOnAttack) isCritOnAttack = true;
            }

            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Skill_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Lightning_RES, status.Lightning_RES_PEN),
                d.DMGTaken_calc(status.Lightning_DMG_Taken, status.Skill_DMG_Taken),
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
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)),
                target.status.MaxToughness, target.status.Toughness,
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "skill"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(ctx, &target);
            }
        }
    }
    //靭性削り
    if(!target.isToughnessBreak())
    {
        target.reduceToughness(ctx, 20.0f, ELEMENT_LIGHTNING, id); 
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
    //キャラの処理
    applySkillDoTDebuff(target, ctx, "main");

    for(Enemy* t : AdjacentTargets)
    {
        if(isSamePath)
        {
            lightCone->onInspectEnemy(ctx, t);
        }

        float adjacentDmgTotal = 0.0f;
        if(!t->isTargetable())
        {
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                t->status.MaxHp, t->status.CurrentHp,
                t->status.MaxToughness, t->status.Toughness,
                t->status.MaxEP, t->status.CurrentEP,
                t->status.MaxShield, t->status.Shield,
                this->name, t->name, 0, false,
                "CtoE",
                "skill_total"
            );
            t->takeDamage(0, this, "skill_total", ctx);
        }
        else
        {
            for(int i = 0; i < SkillHitCount; i++)
            {
                switch(i)
                {
                    case 0: {skillTrajectry = SkillAdjacentTrajectoryTable() * 0.20f; break;}
                    case 1: {skillTrajectry = SkillAdjacentTrajectoryTable() * 0.30f; break;}
                    case 2: {skillTrajectry = SkillAdjacentTrajectoryTable() * 0.50f; break;}
                    default: {skillTrajectry = 0.0f; break;}
                }

                float roll = RandomGen::getRandomFloat();
                isCrit = roll < status.CritRate;
                if(isCrit) isCritOnAttack = true;

                dmg = d.Damage_calc
                (
                    d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
                    d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                    d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Skill_DMG_Boost),
                    d.WeakMultiplier(status.Weaken),
                    d.DamageCalc_defMultiplier(t->status.Level,
                    status.Level, t->status.Def, 0.0f, status.def_Ignore),
                    d.AttributeRes_calc(t->status.Lightning_RES, status.Lightning_RES_PEN),
                    d.DMGTaken_calc(status.Lightning_DMG_Taken, status.Skill_DMG_Taken),
                    d.DMG_Mitigation_Multiplier(t->buffs),
                    d.BreakMulti_calc(t->status.Toughness),
                    &t->getStatus()
                );

                adjacentDmgTotal += dmg;
                BattleLog::addDamage
                (
                    status.MaxHp, status.CurrentHp,
                    status.MaxToughness, status.Toughness,
                    status.MaxEP, status.CurrentEP,
                    status.MaxShield, status.Shield,
                    t->status.MaxHp, math.sub(t->status.CurrentHp, static_cast<int>(dmg)),
                    t->status.MaxToughness, t->status.Toughness,
                    t->status.MaxEP, t->status.CurrentEP,
                    t->status.MaxShield, t->status.Shield,
                    this->name, t->name, static_cast<int>(dmg), isCrit,
                    "CtoE",
                    "skill"
                );
                if(isSamePath && isCrit)
                {
                    lightCone->onWarmerCriticalHit(ctx, t);
                }
            }

            if(!t->isToughnessBreak())
            {
                t->reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
            }
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                t->status.MaxHp, math.sub(t->status.CurrentHp, static_cast<int>(adjacentDmgTotal)),
                t->status.MaxToughness, t->status.Toughness,
                t->status.MaxEP, t->status.CurrentEP,
                t->status.MaxShield, t->status.Shield,
                this->name, t->name, static_cast<int>(adjacentDmgTotal), false,
                "CtoE",
                "skill_total"
            );
            t->takeDamage(static_cast<int>(adjacentDmgTotal), this, "skill_total", ctx);
        }

        //敵1体に対しての処理
        //遺物の処理
        //光円錐の処理
        if(isSamePath)
        {
            lightCone->onInspectEnemyEnd(ctx, t);
            if(t->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(ctx, t);
            if(!t->isAlive()) lightCone->onWarmerKill(ctx);
        }
        //キャラの処理
        applySkillDoTDebuff(*t, ctx, "adjacent");
       
        if(t->isFirstToughnessBreak())
        {
            t->resetFirstToughness();
        }
    }

    //遺物の処理

    //光円錐の処理
    lightCone->onLastSkillLightCone(ctx, targetEnemies, select);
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

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }    

}

void Blade::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Blade::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.insert(targetEnemies.end(), enemies.begin(), enemies.end());

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstUltimateLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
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

    for(auto& enemy : enemies)
    {
        dmg_personal = 0.0f;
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
                this->name, target.name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "ult_total"
            );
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
                d.BaseDmg_calc(status.RealAtk, UltTrajectoryTable(), d.BaseDmg_Additive_calc(this, ctx, &target, "ult")),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Ult_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level,  target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Lightning_RES, status.Lightning_RES_PEN),
                d.DMGTaken_calc(status.Lightning_DMG_Taken, status.Ult_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;
            dmg_personal = dmg;
            
            //靭性削り
            if(!target.isToughnessBreak())
            {
                target.reduceToughness(ctx, 20.0f, ELEMENT_LIGHTNING, id);
            }

            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_personal)), 
                target.status.MaxToughness, target.status.Toughness, 
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg_personal), isCrit,
                "CtoE",
                "ult_total"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(ctx, &target);
            }

            //ダメージを与える
            target.takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
            applyUlt(target, ctx);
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
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
    
}


void Blade::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Blade::applyFollowUp(Enemy& target, BattleContext& ctx, int select)
{
    if(GiftCurrentHitCount >= GiftMaxHitCount || GiftCurrentHitCount < 0) return;
    GiftCurrentHitCount--;
    
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float followUpTrajectry = 0.0f;
    bool isCrit = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onAttack(ctx, targetEnemies);
        lightCone->onInspectEnemy(ctx, &target);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onFollowUpAttack(targetEnemies, ctx, select);
        }
    }
    applyUltDoTDebuff(target, ctx);
    onFollowUpAttack(targetEnemies, ctx, select);

    //EPの追加
    gainEP(10.0f);

    Damage d;
    printf("[%s] 追撃\n", name.c_str());

    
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
        for(int i = 0; i < FollowUpHitCount; i++)
        {
            switch(i)
            {
                case 0: {followUpTrajectry = GiftTrajectoryTable() * 0.15f;  printf("followUpTrajectry0%.3f\n", followUpTrajectry); break;}
                case 1: {followUpTrajectry = GiftTrajectoryTable() * 0.15f;  printf("followUpTrajectry1%.3f\n", followUpTrajectry); break;}
                case 2: {followUpTrajectry = GiftTrajectoryTable() * 0.15f;  printf("followUpTrajectry2%.3f\n", followUpTrajectry); break;}
                case 3: {followUpTrajectry = GiftTrajectoryTable() * 0.15f;  printf("followUpTrajectry3%.3f\n", followUpTrajectry); break;}
                case 4: {followUpTrajectry = GiftTrajectoryTable() * 0.15f;  printf("followUpTrajectry4%.3f\n", followUpTrajectry); break;}
                case 5: {followUpTrajectry = GiftTrajectoryTable() * 0.25f;  printf("followUpTrajectry5%.3f\n", followUpTrajectry); break;}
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
                d.BaseDmg_calc(status.RealAtk, followUpTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Follow_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Lightning_RES, status.Lightning_RES_PEN),
                d.DMGTaken_calc(status.Lightning_DMG_Taken, status.Follow_DMG_Taken),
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
                "follow_up"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(ctx, &target);
            }
        }
        //靭性削り 
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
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
        target.takeDamage(static_cast<int>(dmg_total), this, "follow_up_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(ctx, &target);
        lightCone->onAttackEnd(ctx, targetEnemies);
        lightCone->onBasicAttackEnd(ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(ctx);
        }
    }

    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onFollowUpAttackEnd(targetEnemies, ctx, select);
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
}

void Blade::onMyTurnStart(BattleContext& ctx)
{
    GiftCurrentHitCount++;
    if(GiftCurrentHitCount > GiftMaxHitCount) GiftCurrentHitCount = GiftMaxHitCount;
}

void Blade::onMyTurnEnd(BattleContext& ctx)
{
}

void Blade::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Blade::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Blade::onWarmerCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Blade::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Blade::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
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

