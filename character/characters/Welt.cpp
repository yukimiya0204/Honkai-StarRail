#include <cstdio>
#include <ctime>

#include "Welt.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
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

}

Welt::~Welt()
{
    //何もしない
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

float Welt::UltSpdDownTrajectoryTable() const 
{
    const float table[] = 
    {
        0.32f, 0.328f, 0.336f, 0.344f, 0.352f, 0.36f, 
        0.37f, 0.38f, 0.39f, 0.40f, 0.408f, 0.416f

    };
    return table[UltTrajectory - 1];
}

float Welt::GiftTrajectoryTable() const 
{
    // 40%, 44%, 48%, 52%, 56%, 60%, 65%, 70%, 75%, 80%, 84%, 88%
    const float table[] = 
    { 
        0.30f, 0.33f, 0.36f, 0.39f, 0.42f, 0.45f, 
        0.4875f, 0.525f, 0.5625f, 0.60f, 0.63f, 0.66f
 
    };
    return table[GiftTrajectory - 1];
}

void Welt::applySkillSpdDownDebuff(Enemy& target, BattleContext& ctx)
{
   //内容は明日
}

void Welt::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onBasicAttack(this, ctx);
    //キャラの処理
    //EPの追加
    gainEP(20.0f);

    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());

    float dmg_total = 0.0f;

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
        target.takeDamage(static_cast<int>(dmg_total), ELEMENT_IMAGINARY, this->id,  "basic_total", ctx);
    }
    else
    {
        float basicTrajectry = 0.0f;
        basicTrajectry = BasicTrajectoryTable();

        // 乱数生成の初期化
        srand((unsigned int) time(NULL));
        float roll = (float)rand()/(float)RAND_MAX;
        bool isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
        }

        //ダメージ計算
        float dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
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
            target.reduceToughness(20.0f, ELEMENT_IMAGINARY, id);
        }

        //ログに記録
        BattleLog::addDamage
        (
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)),
            target.status.MaxToughness, target.status.Toughness,
            status.MaxEP, status.CurrentEP,
            "basic_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), ELEMENT_IMAGINARY, this->id,  "basic_total", ctx);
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
    if(isSamePath) lightCone->onBasicAttack(this, ctx);

    //キャラの処理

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

    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onSkill(this, ctx);
    //キャラの処理
    //EPの追加
    gainEP(30.0f);

    Damage d;
    printf("[%s] スキル\n", name.c_str());



    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            this->name, target.name, static_cast<int>(dmg_total), false,
            target.status.MaxHp, target.status.CurrentHp,
            target.status.MaxToughness, target.status.Toughness,
            status.MaxEP, status.CurrentEP,
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), ELEMENT_IMAGINARY, this->id, "skill_total", ctx);
    }
    else
    {
        // 乱数生成の初期化
        srand((unsigned int) time(NULL));
        float roll = (float)rand()/(float)RAND_MAX;
        bool isCrit = false;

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
            target.reduceToughness(20.0f, ELEMENT_IMAGINARY, id);
        }

        //ログに記録
        BattleLog::addDamage
        (
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)),
            target.status.MaxToughness, target.status.Toughness,
            status.MaxEP, status.CurrentEP,
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), ELEMENT_IMAGINARY, this->id, "skill_total", ctx); 
    }
    //最初に狙った敵だけに対しての処理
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
    //キャラの処理
    applySkillSpdDownDebuff(target, ctx);
    

    for(int i = 0; i < SkillHitCount; i++)
    {
        float dmg_personal = 0.0f;

        // 乱数生成の初期化
        srand((unsigned int) time(NULL));
        int idx = rand() % enemies.size();
        Enemy* randomTarget = enemies[idx];

        if(!randomTarget->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage
            (
                this->name, randomTarget->name, static_cast<int>(dmg_personal), false,
                randomTarget->status.MaxHp, randomTarget->status.CurrentHp,
                randomTarget->status.MaxToughness, randomTarget->status.Toughness,
                status.MaxEP, status.CurrentEP,
                "skill_total"
            );
            //ダメージを与える
            randomTarget->takeDamage(static_cast<int>(dmg_personal), ELEMENT_IMAGINARY, this->id, "skill_total", ctx);
        }
        else
        {
            // 乱数生成の初期化
            srand((unsigned int) time(NULL));
            float roll = (float)rand()/(float)RAND_MAX;
            bool isCrit = false;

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
                this->name, randomTarget->name, static_cast<int>(dmg_personal), false,
                randomTarget->status.MaxHp, math.sub(randomTarget->status.CurrentHp, static_cast<int>(dmg_personal)),
                randomTarget->status.MaxToughness, randomTarget->status.Toughness,
                status.MaxEP, status.CurrentEP,
                "skill_total"
            );
            //ダメージを与える
            randomTarget->takeDamage(static_cast<int>(dmg_personal), ELEMENT_IMAGINARY, this->id, "skill_total", ctx);
        }
        dmg_total += dmg_personal;
        //敵１体に対しての処理
        //遺物の処理
        //光円錐の処理
        for(int i = 0; i < party.size(); i++)
        {
            if(party[i]->isSamePath)
            {
                if(randomTarget->isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx);
                if(!randomTarget->isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            }
        }
        //キャラの処理  
        applySkillSpdDownDebuff(target, ctx);
    }

    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onSkill(this, ctx);
    //キャラの処理

    //弱点撃破していたらfirstToughnessをリセット
    for(auto& e : enemies)
    {
        if(e->isFirstToughnessBreak())
        {
            e->resetFirstToughness();
        }
    }

}
