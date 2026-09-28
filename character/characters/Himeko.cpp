#include <cstdio>
#include <ctime>
#include <random>

#include "Himeko.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"





Himeko::Himeko()
{
    //Character基底クラスのメンバを設定
    name = "Himeko";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_FIRE;
    path = PATH_ERUDITION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //固有ステート初期化
        trailblazingCharges = 0;
        canFollowUp         = false;
    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 1; //1~ 7
    SkillTrajectory_Main = 2;//1~ 12
    SkillTrajectory_Sub = 2;
    UltTrajectory = 3;//1~ 12
    GiftTrajectory = 2;//1~ 12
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
float Himeko::BasicTrajectoryTable() const 
{
    // Lv.1～Lv.7: 50%, 60%, 70%, 80%, 90%, 100%, 110%
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Himeko::SkillTrajectoryTable(std::string damage) const 
{
    // 単体: 100, 110, 120, 130, 140, 150, 162, 175, 187, 200, 200, 220
    // 隣接: 40, 44, 48, 52, 56, 60, 65, 70, 75, 80, 80, 88
    const float singleTable[] = { 1.00f, 1.10f, 1.20f, 1.30f, 1.40f, 1.50f, 1.62f, 1.75f, 1.87f, 2.00f, 2.00f, 2.20f };
    const float multiTable[]  = { 0.40f, 0.44f, 0.48f, 0.52f, 0.56f, 0.60f, 0.65f, 0.70f, 0.75f, 0.80f, 0.80f, 0.88f };
    
    if (damage == "single") return singleTable[SkillTrajectory_Main - 1];
    if (damage == "multi")  return multiTable[SkillTrajectory_Sub - 1];
    return 0.0f;
}

float Himeko::UltTrajectoryTable() const 
{
    // Lv.1～Lv.12: 138, 147, 156, 165, 174, 184, 195, 207, 218, 230, 239, 248
    const float table[] = { 1.38f, 1.472f, 1.564f, 1.656f, 1.748f, 1.84f, 1.955f, 2.07f, 2.185f, 2.30f, 2.392f, 2.484f };
    return table[UltTrajectory - 1];
}

float Himeko::GiftTrajectoryTable() const 
{
    // Lv.1～Lv.12: 70, 77, 84, 91, 98, 105, 113, 122, 131, 140, 140, 154
    const float table[] = { 0.70f, 0.77f, 0.84f, 0.91f, 0.98f, 1.05f, 1.1375f, 1.225f, 1.3125f, 1.40f, 1.47f, 1.54f };
    return table[GiftTrajectory - 1];
}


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
        printf("[%s] skillDbuff\n", name.c_str());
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
    printf("[昇格６適用前%s 会心率] : %.2f\n", name.c_str(), status.CritRate);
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

    printf("[昇格６適用後%s 会心率] : %.2f\n", name.c_str(), status.CritRate);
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
    if(isSamePath)  
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onFollowUpAttack(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, &target);
    }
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
    printf("[%s] 追撃発動！\n", name.c_str());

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
            "additional_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "additional_total", ctx);
    }
    else
    {
        for(int i = 0; i < TriggerFollowHitCount; i++)
        {
            switch(i) //SkillTrajectoryTableを追加攻撃用のテーブルに変更する
            {
                case 0: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 1: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 2: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 3: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.60f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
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
                "additional"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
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
            "additional_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "additional_total", ctx);
    }
    //遺物の処理
    //光円錐の処理
    if(isSamePath)  
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onFollowUpAttackEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                   party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                        party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }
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
    if(isSamePath)
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onBasicAttack(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, &target);
    }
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

    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());

    
    //敵が攻撃可能でないとき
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
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.40f;  printf("basicTrajectry%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.60f;  printf("basicTrajectry%.3f\n", basicTrajectry); break;}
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
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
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
            name.c_str(), trailblazingCharges);
        //スタックが3になったら追撃フラグを立てる
        if(trailblazingCharges >= 3)
        {
            canFollowUp         = true;
            trailblazingCharges = 0;
        }
    }

    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onBasicAttackEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak()) {    party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);  // 靭性破壊時の処理
                                                    target.resetFirstToughness(); }
            if(!target.isAlive())               party[i]->lightCone->onKill(party[i], ctx);      // 敵撃破時の処理
            if(isCritOnAttack)                party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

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
    if(isSamePath) 
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onSkill(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, &target);
    }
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

    Damage d;
    printf("[%s] スキル:灼熱の波動\n", name.c_str());

    
    if(!target.isTargetable())
    {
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
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "skill_total"
        );
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {

        for(int i = 0; i < SkillHitCount_Main; i++)
        {
            switch(i)
            {
                case 0: {skillTrajectory = SkillTrajectoryTable("single") * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 1: {skillTrajectory= SkillTrajectoryTable("single") * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 2: {skillTrajectory = SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 3: {skillTrajectory= SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 4: {skillTrajectory = SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 5: {skillTrajectory= SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                case 6: {skillTrajectory = SkillTrajectoryTable("single") * 0.40f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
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
                "skill"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_FIRE, id);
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
            "skill_total"
        );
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
            name.c_str(), trailblazingCharges);
        //スタックが3になったら追撃フラグを立てる
        if(trailblazingCharges >= 3)
        {
            canFollowUp         = true;
            trailblazingCharges = 0;
        }
    }
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                   party[i]->lightCone->onKill(party[i], ctx);        
        }
    }
    //遺物の処理

    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }

    //隣接する敵
    for(auto t : targets)
    {
        if(isSamePath) lightCone->onInspectEnemy(this, ctx, t);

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
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                t->status.MaxHp, math.sub(t->status.CurrentHp, static_cast<int>(dmg_personal)),
                t->status.MaxToughness, t->status.Toughness,
                t->status.MaxEP, t->status.CurrentEP,
                t->status.MaxShield, t->status.Shield,
                this->name, t->name, static_cast<int>(dmg_personal), isCrit,
                "CtoE",
                "skill_total"
            );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }
        else
        {
            for(int i = 0; i < SkillHitCount_Sub; i++)
            {
                switch(i)
                {
                    case 0: {skillTrajectory = SkillTrajectoryTable("multi") * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                    case 1: {skillTrajectory= SkillTrajectoryTable("multi") * 0.20f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
                    case 2: {skillTrajectory = SkillTrajectoryTable("multi") * 0.60f;  printf("SkillTrajectory%.3f\n", skillTrajectory); break;}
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
                    lightCone->onWarmerCriticalHit(this, ctx, t);
                }
                
            }

            //靭性削り
            if(t->isToughnessBreak())
            {
                t->reduceToughness(ctx, 10.0f, ELEMENT_FIRE, id);
            }
            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                t->status.MaxHp, math.sub(t->status.CurrentHp, static_cast<int>(dmg_personal)),
                t->status.MaxToughness, t->status.Toughness,
                t->status.MaxEP, t->status.CurrentEP,
                t->status.MaxShield, t->status.Shield,
                this->name, t->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "skill_total"
            );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }

        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        if(isSamePath)
        {
            lightCone->onInspectEnemyEnd(this, ctx, t);
            if(t->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, t);
            if(!t->isAlive()) lightCone->onWarmerKill(this, ctx);
        }

        for(int i = 0; i < party.size(); i++)
        {
            if(party[i]->isSamePath)
            {
                if(t->isFirstToughnessBreak()){     party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies); // 靭性破壊時の処理
                                                    t->resetFirstToughness(); }
                if(!t->isAlive())                   party[i]->lightCone->onKill(party[i], ctx);      // 敵撃破時の処理
            }
        }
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
    if(isSamePath) 
    {
        lightCone->onSkillEnd(this, ctx, targetEnemies);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(isCritOnAttack) party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }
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
    if(isSamePath) 
    {
        lightCone->onUltimate(this, ctx, targetEnemies);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
    }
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
   
    Damage d;
    printf("[%s] 奥義：終末の業火\n", name.c_str());

    
    for(auto& e : enemies)
    {
        if(isSamePath) lightCone->onInspectEnemy(this, ctx, e);
        float dmg_personal = 0.0f;
        //敵が攻撃可能でないとき
        if(!e->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                e->status.MaxHp, e->status.CurrentHp,
                e->status.MaxToughness, e->status.Toughness,
                e->status.MaxEP, e->status.CurrentEP,
                e->status.MaxShield, e->status.Shield,
                this->name, e->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "ult_total"
            );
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
                d.BaseDmg_calc(status.RealAtk, UltTrajectoryTable(), 0.0f),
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
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                e->status.MaxHp, math.sub(e->status.CurrentHp, static_cast<int>(dmg_personal)),
                e->status.MaxToughness, e->status.Toughness,
                e->status.MaxEP, e->status.CurrentEP,
                e->status.MaxShield, e->status.Shield,
                this->name, e->name, static_cast<int>(dmg_personal), isCrit,
                "CtoE",
                "ult_total"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, e);
            }
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
            
        }
        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        if(isSamePath)
        {
            lightCone->onInspectEnemyEnd(this, ctx, e);
            if(e->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, e);
            if(!e->isAlive()) lightCone->onWarmerKill(this, ctx);
        }

        for(int i = 0; i < party.size(); i++)
        {
            if(party[i]->isSamePath)
            {
                if(e->isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
                if(!e->isAlive())                   party[i]->lightCone->onKill(party[i], ctx);
            }
        }
        //キャラの処理
        HimekoAdditional1(*e);
    }


    
    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    if(isSamePath)  
    {
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onUltimateEnd(this, ctx, targetEnemies); 
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(isCritOnAttack) party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }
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
void Himeko::onMyTurnEnd(BattleContext& ctx) {
}
void Himeko::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) {
    // ターン終了時の処理（なければ空でOK）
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
    name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
}
