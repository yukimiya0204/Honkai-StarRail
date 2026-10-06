#include <cstdio>
#include <ctime>
#include <random>

#include "Himeko.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"





Himeko::Himeko()
{
    //Character基底クラスのメンバを設定
    status.name = "Himeko";
    id   = JsonLoader::nameToId(status.name);
    element = ELEMENT_FIRE;
    path = PATH_ERUDITION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);

    //固有ステート初期化
        trailblazingCharges = 0;
        canFollowUp         = false;
    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    SecretTrajectory = false;//bool型

    BasicAttackHitCount = 2;
    SkillHitCount_Main = 7;
    SkillHitCount_Sub  = 3;
    UltHitCount         = 1;
    TriggerFollowHitCount = 4;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

    
}

//----------------------------------------------------------
//ダメージ倍率テーブル
//---------------------------------------------------------
//追加能力２    
bool Himeko::hasBurnOrHimekoDebuff(const Enemy& target) const 
{
    for(const auto& buff : target.buffs)
    {
        if(buff.type == DEBUFF_BURN ||
           buff.buffId == DEBUFFID_HIMEKO_ADDITIONAL1)
        {
            return true;
        }
    }
    return false;
}

//-------------------------------------------------
//追加能力１，２，３  trueの時だけ　コンストラクタで設定する
//-----------------------------------------------
//追加能力１
void Himeko::HimekoAdditional1(Enemy& target)
{
    float realchance = CalcRealChance(0.50f, status.EffectHit, target.status.EffectRes, target.status.BurnRes);
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    if(roll <= realchance)
    {
        printf("[%s] skillDbuff\n", status.name.c_str());
        BuffEntry buff;
            buff.sourceId = this->id;   // Himeko固有のID
            buff.uniqueId = -1; 
            buff.either   = DEBUFF;
            buff.buffId   = DEBUFFID_HIMEKO_ADDITIONAL1;
            buff.type     = BUFF_DEBUFF_MAX;
            buff.isOwnBuff  = false;
            buff.isChar     = true;
            buff.isSkill   = true;
            buff.isDoT = true;
            buff.value    = 0.30f;
            buff.duration = 2;
            buff.stack   = 0;
            buff.durationType = DURATION_TYPE_TURN;
        
        target.removeBuffByBuffId(buff.buffId);
        target.addBuff(buff);
    }
}


//追加能力３

void Himeko::applyAdditional3Boost()
{
    printf("[昇格６適用前%s 会心率] : %.2f\n", status.name.c_str(), status.CritRate);
    if(!AdditionalAbility3_isOn || !isHpAbove80()) 
    {
        for(size_t i = 0; i < this->buffs.size(); i++)
        {
            if(buffs[i].buffId == BUFFID_HIMEKO_ADDITIONAL3)
            {
                removeBuffByBuffId(BUFFID_HIMEKO_ADDITIONAL3);
            }
        }
        return;
    }

    BuffEntry buff;
        buff.sourceId = this->id;   // Himeko固有のID
        buff.uniqueId = -1;
        buff.either     = BUFF;
        buff.buffId     = BUFFID_HIMEKO_ADDITIONAL3;
        buff.type       = BUFF_CRIT_RATE_UP;
        buff.isOwnBuff  = true;
        buff.isChar      = true;
        buff.isSkill    = true;
        buff.isDoT = false;
        buff.value      = 0.15f;
        buff.duration   = -1;
        buff.stack      = 0;
        buff.durationType = DURATION_TYPE_FOREVER;
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);

    printf("[昇格６適用後%s 会心率] : %.2f\n", status.name.c_str(), status.CritRate);
    return ;
}


bool Himeko::isHpAbove80() const 
{
    if(status.MaxHp <= 0) return false;
    float hpRate = (float)status.CurrentHp / (float)status.MaxHp;
    return hpRate >= 0.80f;
}

void Himeko::triggerFollowUp(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float TriggerFollowTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    lightCone->onFirstFollowUpAttackLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
        }
    }
    applyAdditional3Boost();
    //EPの追加
    gainEP(10.0f);

    Damage d;
    printf("[%s] 追撃発動！\n", status.name.c_str());

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "additional_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "additional_total", ctx);
    }
    else
    {
        for(int i = 0; i < TriggerFollowHitCount; i++)
        {
            switch(i) //SkillTrajectoryTableを追加攻撃用のテーブルに変更する
            {
                case 0: {TriggerFollowTrajectry = mTable.Himeko_GiftTrajectoryTable.Get() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 1: {TriggerFollowTrajectry = mTable.Himeko_GiftTrajectoryTable.Get() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 2: {TriggerFollowTrajectry = mTable.Himeko_GiftTrajectoryTable.Get() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 3: {TriggerFollowTrajectry = mTable.Himeko_GiftTrajectoryTable.Get() * 0.60f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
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
                d.BaseDmg_calc(status.RealAtk, TriggerFollowTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Fire_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Follow_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );
            dmg_total += dmg;

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "additional" );
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
        }

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "additional_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "additional_total", ctx);
    }
    //遺物の処理
    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    lightCone->onLastFollowUpAttackLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
        }
    }
    applyAdditional3Boost();
    HimekoAdditional1(target);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //フラグをリセット
    canFollowUp = false;

    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }

}

Himeko::~Himeko()
{
    //何もしない
}


//---------------------------------------------------------
//通常攻撃、スキル、ウルト、天賦詳細
//---------------------------------------------------------

void Himeko::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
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
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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
    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    //EPの追加
    gainEP(20.0f);

    
    //敵が攻撃可能でないとき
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
                case 0: {basicTrajectry = mTable.Himeko_BasicTrajectoryTable.Get() * 0.40f;  printf("basicTrajectry%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = mTable.Himeko_BasicTrajectoryTable.Get() * 0.60f;  printf("basicTrajectry%.3f\n", basicTrajectry); break;}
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
                d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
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

    //キャラの処理
    
    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    if(AdditionalAbility1_isOn)
    {
        HimekoAdditional1(target);   
    }
    //敵が弱点撃破されていたら炎核スタックを積む
    if(target.isFirstToughnessBreak())
    {
        trailblazingCharges++;
        printf("[%s] 炎核スタック: %d / 3\n", 
            status.name.c_str(), trailblazingCharges);
        //スタックが3になったら追撃フラグを立てる
        if(trailblazingCharges >= 3)
        {
            canFollowUp         = true;
            trailblazingCharges = 0;
        }
    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastBasicLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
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
    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, ctx, select);
    }

}

void Himeko::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] スキル:灼熱の波動\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Enemy*>& targets = ctx.getAdjacentTargets(&target, select);
    BattleSimulator& sim = ctx.getBattleSimulator();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    for(Enemy* e : targets)
    {
        targetEnemies.push_back(e);
    }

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
    applyAdditional3Boost();
    float dmgBoostAdd = 0.20f;
    if(hasBurnOrHimekoDebuff(target))
    {
            status.Skill_DMG_Boost += dmgBoostAdd;
            printf("[昇格4] 燃焼/デバフ確認 → スキルダメージ +20%% [%.2f]\n", status.Skill_DMG_Boost);
    }

    //EPの追加
    gainEP(30.0f);



    
    if(!target.isTargetable())
    {
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {

        for(int i = 0; i < SkillHitCount_Main; i++)
        {
            switch(i)
            {
                case 0: {skillTrajectory = mTable.Himeko_SkillSingleTrajectoryTable.Get() * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 1: {skillTrajectory= mTable.Himeko_SkillSingleTrajectoryTable.Get() * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 2: {skillTrajectory = mTable.Himeko_SkillSingleTrajectoryTable.Get() * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 3: {skillTrajectory= mTable.Himeko_SkillSingleTrajectoryTable.Get() * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 4: {skillTrajectory = mTable.Himeko_SkillSingleTrajectoryTable.Get() * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 5: {skillTrajectory= mTable.Himeko_SkillSingleTrajectoryTable.Get() * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 6: {skillTrajectory = mTable.Himeko_SkillSingleTrajectoryTable.Get() * 0.40f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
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
                d.BaseDmg_calc(status.RealAtk, skillTrajectory, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            //ダメージを合計
            dmg_total += dmg;   

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_FIRE, id);
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);

        //キャラの処理
        if(hasBurnOrHimekoDebuff(target))
        {
            status.Skill_DMG_Boost -= dmgBoostAdd;
        }
    }

    //キャラの処理
    applyAdditional3Boost();
    HimekoAdditional1(target);
    //敵が弱点撃破されていたら炎核スタックを積む
    if(target.isFirstToughnessBreak())
    {
        trailblazingCharges++;
        printf("[%s] 炎核スタック: %d / 3\n", 
            status.name.c_str(), trailblazingCharges);
        //スタックが3になったら追撃フラグを立てる
        if(trailblazingCharges >= 3)
        {
            canFollowUp         = true;
            trailblazingCharges = 0;
        }
    }
    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //遺物の処理

    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }

    //隣接する敵
    for(auto t : targets)
    {
        lightCone->onFirstInspectEnemyLightCone(ctx, t);

        float dmg_personal = 0.0f;

        if(hasBurnOrHimekoDebuff(*t))
        {
            status.Skill_DMG_Boost += dmgBoostAdd;
            printf("[昇格4] 燃焼/デバフ確認 → スキルダメージ +20%% [%.2f]\n", status.Skill_DMG_Boost);
        }

        if(!t->isTargetable())
        {
            isCrit = false;
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }
        else
        {
            for(int i = 0; i < SkillHitCount_Sub; i++)
            {
                switch(i)
                {
                    case 0: {skillTrajectory = mTable.Himeko_SkillMultiTrajectoryTable.Get() * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                    case 1: {skillTrajectory= mTable.Himeko_SkillMultiTrajectoryTable.Get() * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                    case 2: {skillTrajectory = mTable.Himeko_SkillMultiTrajectoryTable.Get() * 0.60f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                    default: break;
                }
                // 乱数生成の初期化
                float roll = RandomGen::getRandomFloat();
                bool isCrit = false;

                if(roll < status.CritRate)
                {
                    isCrit = true;    
                    if(isCritOnAttack == false) isCritOnAttack = true;
                }

                //ダメージ計算
                dmg = d.Damage_calc
                (
                    d.BaseDmg_calc(status.RealAtk, skillTrajectory, 0),
                    d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                    d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
                    d.WeakMultiplier(status.Weaken),
                    d.DamageCalc_defMultiplier(t->status.Level,
                    status.Level, t->status.RealDef, 0.0f, status.def_Ignore),
                    //次は属性耐性係数から
                    d.AttributeRes_calc(t->status.Fire_RES, status.Fire_RES_PEN),
                    d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
                    d.DMG_Mitigation_Multiplier(t->buffs),
                    d.BreakMulti_calc(t->status.Toughness),
                    &t->getStatus()
                );
                //ダメージを合計
                dmg_personal += dmg;
                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg), "CtoE", "skill" );

                lightCone->onCriticalHitLightCone(ctx, t, isCrit);
                
            }

            //靭性削り
            if(t->isToughnessBreak())
            {
                t->reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
            }
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }

        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightCone->onLastInspectEnemyLightCone(ctx, t);
        //キャラの処理
        for(int i = 0; i < party.size(); i++)
        {
            if(party[i] != this)
            {
                party[i]->onAttackEnd(targetEnemies, ctx, select);
                party[i]->onSkillEnd(targetEnemies, ctx, select);
            }
        }
        HimekoAdditional1(*t);
        if(hasBurnOrHimekoDebuff(*t))
        {
            status.Skill_DMG_Boost -= dmgBoostAdd;
            printf("[昇格4] 燃焼/デバフ確認 → スキルダメージ +20%% [%.2f]\n", status.Skill_DMG_Boost);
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
    applyAdditional3Boost();
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, ctx, select);
    }

}

void Himeko::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    // 他のキャラクターにスキルを使用する場合の処理（ないので空でOK）  
}

void Himeko::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] 奥義：終末の業火\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;

    for(auto& e : enemies)
    {
        targetEnemies.push_back(e);
    }


   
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
    applyAdditional3Boost();

    //EPの追加と消費
    consumeEP();
    gainEP(5.0f);
   


    
    for(auto& e : enemies)
    {
        lightCone->onFirstInspectEnemyLightCone(ctx, e);
        float dmg_personal = 0.0f;
        //敵が攻撃可能でないとき
        if(!e->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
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

            //ダメージ計算
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(status.RealAtk, mTable.Himeko_UltTrajectoryTable.Get(), 0.0f),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(e->status.Level,
                status.Level, e->status.RealDef, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(e->status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(e->status.Toughness),
                &e->getStatus()
            );
            //ダメージを合計
            dmg_personal += dmg;

            //靭性削り
            if(!e->isToughnessBreak())
            {
                e->reduceToughness(ctx, 20.0f, ELEMENT_FIRE, id);
            }
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg_personal), "CtoE", "ult_total" );
            lightCone->onCriticalHitLightCone(ctx, e, isCrit);
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
            
        }
        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightCone->onLastInspectEnemyLightCone(ctx, e);
        //キャラの処理
        HimekoAdditional1(*e);
    }


    
    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightCone->onLastUltimateLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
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
    //奥義でも炎核スタックを積む
    trailblazingCharges++;
    if(trailblazingCharges >= 3)
    {
        canFollowUp = true;
        trailblazingCharges = 0;
    }
    applyAdditional3Boost();

    //弱点撃破していたらfirstToughnessをリセット
    for(auto& e : enemies)
    {
        if(e->isFirstToughnessBreak())
        {
            e->resetFirstToughness();
        }
    }

    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, ctx, select);
    }

}

void Himeko::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
    // 他のキャラクターに必殺技を使用する場合の処理（ないので空でOK）  
}

void Himeko::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
}
void Himeko::onAlive(BattleContext& ctx)
{

}
void Himeko::onDead(BattleContext& ctx)
{
    
}

void Himeko::onTurnStart(BattleContext& ctx) {
    // ターン開始時の処理（なければ空でOK）
}
void Himeko::onMyTurnStart(BattleContext& ctx) {
}
void Himeko::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) {
}
void Himeko::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) {
    // ターン終了時の処理（なければ空でOK）
}
void Himeko::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Himeko::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Himeko::onHealStart(Character& target, BattleContext& ctx)
{
}

void Himeko::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Himeko::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Himeko::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Himeko::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Himeko::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Himeko::onTakeDamaged(Enemy& target, BattleContext& ctx, int select) {
    // ダメージを受けた時の処理（なければ空でOK）
}

void Himeko::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Himeko::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    applyBuffsByDamageTaken(*this, ctx);
    applyAdditional3Boost();//姫子の追加3
    Status_ClampHp(&status);

    if(!isAlive())
    {
        onDead(ctx);
        applyBuffsByDeath(*this, ctx);
    }

    printf("[%s] %dダメージ -> %d/%d\n",
    status.name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
}
