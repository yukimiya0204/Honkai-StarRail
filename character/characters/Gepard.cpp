#include <cstdio>
#include <ctime>

#include "Gepard.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"

Gepard::Gepard()
{
    //Character基底クラスのメンバを設定
    name = "Gepard";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_ICE;
    path = PATH_PRESERVATION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    additional3AtkBoost = 0.35f;
    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 1; //1~ 7
    SkillTrajectory = 1;//1~ 12
    UltTrajectory = 1;//1~ 12
    GiftTrajectory = 1;//1~ 12

    skillBaseHitRate = 0.65f;

    canApplyGiftForDeath = true;

    BasicAttackHitCount = 2; 
    SkillHitCount = 3;


    AdditionalAbility1_isOn = true;
    AdditionalAbility2_isOn = true;
    AdditionalAbility3_isOn = true;

}

float Gepard::BasicTrajectoryTable() const 
{
    const float table[] = {0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f};
    return table[BasicTrajectory - 1];
}


float Gepard::SkillTrajectoryTable() const
{
    const float table[] = {1.00f, 1.10f, 1.20f, 1.30f, 1.40f, 1.50f, 1.625f, 1.75f, 1.875f, 2.00f, 2.10f, 2.20f};
    return table[SkillTrajectory - 1];
}

float Gepard::SkillAdditionalDamageTrajectoryTable() const
{
    const float table[] = {0.30f, 0.33f, 0.36f, 0.39f, 0.42f, 0.45f, 0.4875f, 0.525f, 0.5625f, 0.60f, 0.63f, 0.66f};
    return table[SkillTrajectory - 1];
}

float Gepard::UltDefenseTrajectoryTable() const
{
    const float table[] = {0.30f, 0.31875f, 0.3375f, 0.35625f, 0.375f, 0.39f, 0.405f, 0.42f, 0.435f, 0.45f, 0.465f, 0.48f};
    return table[UltTrajectory - 1];
}

float Gepard::UltDefenseValueTrajectoryTable() const
{
    const float table[] = {150.0f, 240.0f, 307.5f, 375.0f, 420.0f, 465.0f, 498.75f, 532.5f, 566.25f, 600.0f, 633.75f, 667.5f};
    return table[UltTrajectory - 1];
}

float Gepard::GiftTrajectoryTable() const
{
    const float table[] = {0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40625f, 0.4375f, 0.46875f, 0.50f, 0.525f, 0.55f};
    return table[GiftTrajectory - 1];
}

void Gepard::applySkillDebuffs(BattleContext& ctx, Enemy& target)
{
    BuffEntry buff;
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_GEPARD_SKILL_FROZEN;
    buff.type = DEBUFF_FROZEN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = SkillAdditionalDamageTrajectoryTable();
    buff.duration = 1; 
    buff.durationType = DURATION_TYPE_SUSTAIN;
    target.removeBuffByBuffId(DEBUFFID_GEPARD_SKILL_FROZEN);
    target.addBuff(buff);
}

void Gepard::applyUltimateShieldBuff(BattleContext& ctx, Character& target)
{
    Damage d;
    //3ターン継続なので、シールドのバフを用意するかどうか検討中です。　buffidにはそれ関連のものは追加していない。
    float shieldValue = d.ShieldValue_calc
    (
        status.RealDef, 
        UltDefenseTrajectoryTable(),
        UltDefenseValueTrajectoryTable(),
        status.shieldBoost
    );
    target.status.Shield += shieldValue;
}

void Gepard::applyGiftForDeath(BattleContext& ctx)
{
    printf("[%s]体力 %d/ 最大体力 %d\n", name.c_str(), status.CurrentHp, status.MaxHp);
    status.CurrentHp += status.MaxHp * GiftTrajectoryTable();
    Status_ClampHp(&status); //一応
    printf("[%s]体力 %d/ 最大体力 %d\n", name.c_str(), status.CurrentHp, status.MaxHp);
}

void Gepard::applyAdditional1(BattleContext& ctx)
{
    if(!AdditionalAbility1_isOn) return;

}

//追加能力2
void Gepard::applyAdditional2(BattleContext& ctx)
{
    if(!AdditionalAbility2_isOn) return;
    gainEP(status.MaxEP);
}

void Gepard::applyAdditional3(BattleContext& ctx)
{
    if(!AdditionalAbility3_isOn) return;

    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_GEPARD_ADDITIONAL3;
    buff.type = BUFF_ATK_VALUE_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = status.RealDef * additional3AtkBoost;
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER;

    printf("[%s] 攻撃力バフが適用されました。\n", name.c_str());

    removeBuffByBuffId(BUFFID_GEPARD_ADDITIONAL3); //既存のバフを削除
    addBuff(buff);
}

Gepard::~Gepard()
{
}



//通常攻撃  
void Gepard::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float basicTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;

    // 遺物の処理
    // 光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onBasicAttack(this, ctx, targetEnemies);
    }
    // キャラの処理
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

    printf("[%s]通常攻撃\n", name.c_str());
    Damage d;

    if(!target.isTargetable())
    {
        // ログに記録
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
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "basic_total"
        );
        // ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; ++i)
        {
            switch(i)
            {
                case 0: {basicTrajectory = BasicTrajectoryTable() * 0.50f; printf("Basic Trajectory: %f\n", basicTrajectory); break;}
                case 1: {basicTrajectory = BasicTrajectoryTable() * 0.50f; printf("Basic Trajectory: %f\n", basicTrajectory); break;}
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
                d.BaseDmg_calc(status.RealAtk, basicTrajectory, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Ice_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Ice_RES, status.Ice_RES_PEN),
                d.DMGTaken_calc(status.Ice_DMG_Taken, status.Basic_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;

            //ログの記録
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
            target.reduceToughness(ctx, 20.0f, ELEMENT_ICE, id);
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
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                        party[i]->lightCone->onCriticalHit(party[i], ctx);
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
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
}



void Gepard::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onSkill(this, ctx, targetEnemies);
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
    //EPの追加
    gainEP(30.0f);

    printf("[%s] スキル:\n", name.c_str());
    Damage d;

    if(!target.isTargetable())
    {
        //ログの記録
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
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillHitCount; ++i)
        {
            switch(i)
            {
                case 0: {skillTrajectory = SkillTrajectoryTable() * 0.15f; printf("Skill Trajectory: %f\n", skillTrajectory); break;}
                case 1: {skillTrajectory = SkillTrajectoryTable() * 0.35f; printf("Skill Trajectory: %f\n", skillTrajectory); break;}
                case 2: {skillTrajectory = SkillTrajectoryTable() * 0.50f; printf("Skill Trajectory: %f\n", skillTrajectory); break;}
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
                d.DamageCoefficient_calc(status.Ice_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Ice_RES, status.Ice_RES_PEN),
                d.DMGTaken_calc(status.Ice_DMG_Taken, status.Basic_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;

            //ログの記録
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
            target.reduceToughness(ctx, 30.0f, ELEMENT_QUANTUM, id);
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
    }

    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onUltimateEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                        party[i]->lightCone->onCriticalHit(party[i], ctx);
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
    float roll = RandomGen::getRandomFloat();
    bool isDebuffHit = (roll < d.DebuffHitRate_calc(skillBaseHitRate, status.EffectHit, target.status.EffectRes, 0.0f));
    //凍結する
    if(isDebuffHit)
    {
        applySkillDebuffs(ctx, target);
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

void Gepard::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Gepard::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::useUltimateToCharacter(Character& target, BattleContext& ctx, int select) 
{
    std::vector<Character*> party = ctx.getParty();
    std::vector<Character*> targetCharacters;
    targetCharacters.insert(targetCharacters.end(), party.begin(), party.end());

    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onUltimate(this, ctx, targetEnemies);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateToCharacterStart(targetCharacters, ctx, select);
        }
    }
    
    //EPの追加と消費
    consumeEP();
    gainEP(5.0f);

    printf("[%s] 必殺技:\n", name.c_str());

    for(int i = 0; i < party.size(); i++)
    {
        applyUltimateShieldBuff(ctx, *party[i]);
    }

    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onUltimateEnd(this, ctx, targetEnemies);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateToCharacterEnd(targetCharacters, ctx, select);
        }
    }
}

void Gepard::onBattleStart(BattleContext& ctx)
{
}

void Gepard::onAlive(BattleContext& ctx)
{
}

void Gepard::onDead(BattleContext& ctx)
{
    applyGiftForDeath(ctx);
}

void Gepard::onTurnStart(BattleContext& ctx)
{
}

//ターンの初めにジェパードの攻撃力を修正する
void Gepard::onMyTurnStart(BattleContext& ctx)
{
    if(isBuffActive(BUFFID_GEPARD_ADDITIONAL3))
    {
        removeBuffEffect(getBuff(BUFFID_GEPARD_ADDITIONAL3));
    }
    applyAdditional3(ctx);
}

void Gepard::onMyTurnEnd(BattleContext& ctx)
{
}

void Gepard::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onHealStart(Character& target, BattleContext& ctx)
{
}

void Gepard::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Gepard::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Gepard::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Gepard::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Gepard::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Gepard::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
}

