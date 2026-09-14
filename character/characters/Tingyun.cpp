#include <cstdio>
#include <ctime>


#include "Tingyun.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"




Tingyun::Tingyun()
{
    //Character基底クラスのメンバを設定
    
    name = "Tingyun";
    id   = JsonLoader::nameToId(name);
    printf("[Tingyun コンストラクタ]id : %d\n", id);
    element = ELEMENT_LIGHTNING;
    path = PATH_HARMONY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 4; //1~ 7
    SkillTrajectory = 6;//1~ 12
    UltTrajectory = 6;//1~ 12
    GiftTrajectory = 6;//1~ 12

    BasicAttackHitCount = 2;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false
}

Tingyun::~Tingyun()
{
    //何もしない
}

float Tingyun::BasicTrajectoryTable() const 
{
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Tingyun::SkillTrajectoryTable() const
{
    const float table[] = {};
    return table[SkillTrajectory - 1];
}

float Tingyun::SkillAttackTrajectoryTable() const   
{
    const float table[] = {};
    return table[SkillTrajectory - 1]; 
}


void Tingyun::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onBasicAttack(this, ctx);
    //キャラの処理

    //EPの追加
    gainEP(0.02f);

    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            this->name, target.name, static_cast<int>(dmg_total), false,
            target.status.MaxHp, target.status.CurrentHp,
            target.status.MaxToughness, target.status.Toughness,
            status.MaxEP, status.CurrentEP,
            "basic_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), ELEMENT_LIGHTNING, this->id,  "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.30f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.70f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
                default: break;
            }
            // 乱数生成の初期化
            float roll = RandomGen::getRandomFloat();
            bool isCrit = false;

            if(roll < status.CritRate)
            {
                isCrit = true;    
            }
            //ダメージ計算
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
                this->name, target.name, static_cast<int>(dmg), isCrit,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg)),
                target.status.MaxToughness, target.status.Toughness,
                status.MaxEP, status.CurrentEP, 
                "basic"
            );
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(10.0f, ELEMENT_LIGHTNING, id);
        }
        //ログに記録
        BattleLog::addDamage
        (
            this->name, target.name, static_cast<int>(dmg_total), false,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)), 
            target.status.MaxToughness, target.status.Toughness, 
            status.MaxEP, status.CurrentEP, 
            "basic_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), ELEMENT_LIGHTNING, this->id, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
        }
    }
    if(isSamePath) lightCone->onBasicAttackEnd(this, ctx);

    //キャラの処理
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

void Tingyun::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onSkill();
    //キャラの処理

    //EPの追加
    gainEP(30.0f);

    Damage d;
    printf("[%s]スキル\n", name.c_str());

        

    
}

void Tingyun::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onUltimate();
    //キャラの処理

    //EPの追加と消費
    consumeEP();
    gainEP(5.0f);

    Damage d;
    printf("[%s]必殺技\n", name.c_str());

    //対象にEPを付与
    target.gainEP(50.0f);



    
}





