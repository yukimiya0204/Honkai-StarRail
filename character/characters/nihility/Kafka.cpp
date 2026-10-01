#include <cstdio>
#include <ctime>


#include "Kafka.h"
#include "../../../battle/BattleLog.h"
#include "../../../common/DoTCalc.h"
#include "../../../battle/DamageCalc.h"
#include "../../../battle/BattleSimulator.h"
#include "../../../loader/JsonLoader.h"
#include "../../../battle/BattleContext.h"

Kafka::Kafka()
{
    //Character基底クラスのメンバを設定
    
    name = "Kafka";
    id   = JsonLoader::nameToId(name);
    printf("[Kafka コンストラクタ]id : %d\n", id);
    element = ELEMENT_LIGHTNING;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 2; //1~ 7
    SkillTrajectory = 4;//1~ 12
    UltTrajectory = 4;//1~ 12
    GiftTrajectory = 5;//1~ 12

    BasicAttackHitCount = 2;
    SkillHitCount = 3;
    FollowUpHitCount = 6;
    GiftMaxHitCount = 2;
    GiftCurrentHitCount = 0;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

}

Kafka::~Kafka()
{
    //何もしない
}

float Kafka::BasicTrajectoryTable() const 
{
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Kafka::SkillTrajectoryTable()const
{
    const float table[] = { 1.10f, 1.21f, 1.32f, 1.43f, 1.54f, 1.65f, 1.7875f, 1.925f, 2.0625f, 2.20f, 2.31f, 2.42f };
    return table[SkillTrajectory - 1];
}

float Kafka::SkillAdjacentTrajectoryTable() const
{
    const float table[] = { 0.80f, 0.88f, 0.96f, 1.04f, 1.12f, 1.20f, 1.30f, 1.40f, 1.50f, 1.60f, 1.68f, 1.76f };
    return table[SkillTrajectory - 1];
}

float Kafka::SkillDoTTrajectoryTable() const
{
    const float table[] = { 0.30f, 0.33f, 0.36f, 0.39f, 0.42f, 0.45f, 0.4875f, 0.525f, 0.5625f, 0.60f, 0.63f, 0.66f };
    return table[SkillTrajectory - 1];
}

float Kafka::SkillDoTAdjacentTrajectoryTable() const
{
    const float table[] = { 0.60f, 0.615f, 0.63f, 0.645f, 0.66f, 0.675f, 0.69375f, 0.7125f, 0.73125f, 0.75f, 0.765f, 0.78f };
    return table[SkillTrajectory - 1];
}

float Kafka::UltTrajectoryTable() const
{
    const float table[] = { 0.48f, 0.512f, 0.544f, 0.576f, 0.608f, 0.64f, 0.68f, 0.72f, 0.76f, 0.80f, 0.832f, 0.864f };
    return table[UltTrajectory - 1];
}

float Kafka::UltDoTQuickDebuffTrajectoryTable() const
{
    const float table[] = { 0.80f, 0.82f, 0.84f, 0.86f, 0.88f, 0.90f, 0.925f, 0.95f, 0.975f, 1.00f, 1.02f, 1.04f };
    return table[UltTrajectory - 1];
}

float Kafka::UltDoTDebuffTrajectoryTable() const
{
    const float table[] = { 1.16f, 1.26875f, 1.3775f, 1.48625f, 1.595f, 1.758125f, 1.975625f, 2.2475f, 2.57375f, 2.90f, 3.041375f, 3.18275f };
    return table[UltTrajectory - 1];
}

float Kafka::GiftTrajectoryTable() const
{
    const float table[] = { 0.42f, 0.518f, 0.616f, 0.714f, 0.812f, 0.91f, 1.0325f, 1.155f, 1.2775f, 1.40f, 1.498f, 1.596f };
    return table[GiftTrajectory - 1];
}

void Kafka::applySkillDoTDebuff(Enemy& target, BattleContext& ctx, const std::string& type)
{
    float doTTrajectory = 0.0f;
    if(type == "main")
    {
        // メインターゲットに対して持続ダメージ系デバフを発動させる処理
        doTTrajectory = SkillDoTTrajectoryTable();
    }
    else if(type == "adjacent")
    {
        // 隣接ターゲットに対して持続ダメージ系デバフを発動させる処理
        doTTrajectory = SkillDoTAdjacentTrajectoryTable();
    }

    if(std::any_of(target.buffs.begin(), target.buffs.end(), [](const BuffEntry& b){ return b.isDoT; }))
    {
        for(auto& buff : target.buffs)
        {
            if(buff.isDoT)
            {
                Character* character = ctx.getCharacterById(buff.sourceId);
                if(character->isSamePath)
                {
                    character->lightCone->onDoT(ctx, &target);
                }
                if(buff.isDoT && buff.isSkill) 
                {
                    applySkillDoTFromSkillDoT(target, ctx, *character, buff, doTTrajectory);
                }
                else
                {
                    applySkillDoTFromDoT(target, ctx, *character, buff, doTTrajectory);
                }
            }
        }
    }   
}

void Kafka::applySkillDoTFromDoT(Enemy& target, BattleContext& ctx, Character& character, BuffEntry& buff, float trajectory)
{
    float dmg = target.DoTDmg(ctx, buff, &character) * trajectory;
    
    target.takeDamage(static_cast<int>(dmg), this, "skill_dot", ctx);
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "skill_dot" );

}

void Kafka::applySkillDoTFromSkillDoT(Enemy& target, BattleContext& ctx, Character& character, BuffEntry& buff, float trajectory)
{
    float dmg = target.SkillDoTDmg(ctx, buff, &character) * trajectory;
    
    target.takeDamage(static_cast<int>(dmg), this, "skill_dot", ctx);
    
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "skill_dot" );

    
}

void Kafka::applyUlt(Enemy& target, BattleContext& ctx)
{
    applyUltDoTDebuff(target, ctx);
    applyUltDoT(target, ctx);
}

void Kafka::applyUltDoTDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_KAFKA_ULT_SHOCK;
    buff.type = DEBUFF_SHOCK; // ウルトの行動遅延デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = UltDoTQuickDebuffTrajectoryTable();
    buff.duration = 2; 
    buff.durationType = DURATION_TYPE_TURN;

    target.removeBuffByBuffId(DEBUFFID_KAFKA_ULT_SHOCK);
    target.addBuff(buff);
}

void Kafka::applyUltDoT(Enemy& target, BattleContext& ctx)
{
    if(!target.isBuffActive(DEBUFFID_KAFKA_ULT_SHOCK)) return;
    float dmg = target.SkillDoTDmg(ctx, target.getBuff(DEBUFFID_KAFKA_ULT_SHOCK), this) * UltDoTQuickDebuffTrajectoryTable();
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "ult_dot" );

    target.takeDamage(static_cast<int>(dmg), this, "ult_dot", ctx);
}


void Kafka::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());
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

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り 
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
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
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }    
}


void Kafka::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] 戦闘スキル\n", name.c_str());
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
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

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
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
    }
    //靭性削り
    if(!target.isToughnessBreak())
    {
        target.reduceToughness(ctx, 20.0f, ELEMENT_LIGHTNING, id); 
    }
    //ログに記録
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        
    //ダメージを与える
    target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    //遺物の処理
    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    applySkillDoTDebuff(target, ctx, "main");

    for(Enemy* t : AdjacentTargets)
    {
        lightCone->onFirstInspectEnemyLightCone(ctx, t);

        float adjacentDmgTotal = 0.0f;
        if(!t->isTargetable())
        {
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), false, 0, "CtoE", "skill_total" );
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
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
                lightCone->onCriticalHitLightCone(ctx, t, isCrit);
            }

            if(!t->isToughnessBreak())
            {
                t->reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
            }
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), false, static_cast<int>(adjacentDmgTotal), "CtoE", "skill_total" );
            t->takeDamage(static_cast<int>(adjacentDmgTotal), this, "skill_total", ctx);
        }

        //敵1体に対しての処理
        //遺物の処理
        //光円錐の処理
        lightCone->onLastInspectEnemyLightCone(ctx, t);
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

void Kafka::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Kafka::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] 奥義：\n", name.c_str());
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


    for(auto& enemy : enemies)
    {
        lightCone->onFirstInspectEnemyLightCone(ctx, enemy);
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
                d.BaseDmg_calc(status.RealAtk, UltTrajectoryTable(), d.BaseDmg_Additive_calc(this, ctx, &target, "ult")),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Ult_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(enemy->status.Level,
                status.Level,  enemy->status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(enemy->status.Lightning_RES, status.Lightning_RES_PEN),
                d.DMGTaken_calc(status.Lightning_DMG_Taken, status.Ult_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(enemy->status.Toughness),
                &enemy->getStatus()
            );

            dmg_total += dmg;
            dmg_personal = dmg;
            
            //靭性削り
            if(!enemy->isToughnessBreak())
            {
                enemy->reduceToughness(ctx, 20.0f, ELEMENT_LIGHTNING, id);
            }

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
            lightCone->onCriticalHitLightCone(ctx, enemy, isCrit);

            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
            applyUlt(*enemy, ctx);
        }
        //敵１体の処理
        //遺物の処理
        //光円錐の処理
        lightCone->onLastInspectEnemyLightCone(ctx, enemy);
        //キャラの処理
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


void Kafka::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Kafka::applyFollowUp(Enemy& target, BattleContext& ctx, int select)
{
    if(GiftCurrentHitCount >= GiftMaxHitCount || GiftCurrentHitCount < 0) return;
    GiftCurrentHitCount--;
    
    Damage d;
    printf("[%s] 追撃\n", name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float followUpTrajectry = 0.0f;
    bool isCrit = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstFollowUpAttackLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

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

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "follow_up" );
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り 
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "follow_up_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightCone->onLastFollowUpAttackLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);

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
    resetEnemyFirstToughness(ctx);
}

void Kafka::onBattleStart(BattleContext& ctx)
{
}

void Kafka::onAlive(BattleContext& ctx)
{
}

void Kafka::onDead(BattleContext& ctx)
{
}

void Kafka::onTurnStart(BattleContext& ctx)
{
}

void Kafka::onMyTurnStart(BattleContext& ctx)
{
    GiftCurrentHitCount++;
    if(GiftCurrentHitCount > GiftMaxHitCount) GiftCurrentHitCount = GiftMaxHitCount;
}

void Kafka::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Kafka::onWarmerCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Kafka::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Kafka::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}


void Kafka::onHealStart(Character& target, BattleContext& ctx)
{
}

void Kafka::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Kafka::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Kafka::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Kafka::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Kafka::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

