#include <cstdio>
#include <ctime>

#include "Gepard.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"

Gepard::Gepard()
{
    //Character基底クラスのメンバを設定
    status.name = "Gepard";
    id   = JsonLoader::nameToId(status.name);
    element = ELEMENT_ICE;
    path = PATH_PRESERVATION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);

    additional3AtkBoost = 0.35f;
    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    skillBaseHitRate = 0.65f;

    canApplyGiftForDeath = true;

    BasicAttackHitCount = 2; 
    SkillHitCount = 3;


    AdditionalAbility1_isOn = true;
    AdditionalAbility2_isOn = true;
    AdditionalAbility3_isOn = true;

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
    buff.value = mTable.Gepard_SkillAdditionalDamageTrajectoryTable.Get();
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
        mTable.Gepard_UltDefenseTrajectoryTable.Get(),
        mTable.Gepard_UltDefenseValueTrajectoryTable.Get(),
        status.shieldBoost
    );
    target.status.Shield += shieldValue;
}

void Gepard::applyGiftForDeath(BattleContext& ctx)
{
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
    status.CurrentHp += status.MaxHp * mTable.Gepard_GiftTrajectoryTable.Get();
    Status_ClampHp(&status); //一応
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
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

    printf("[%s] 攻撃力バフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_GEPARD_ADDITIONAL3); //既存のバフを削除
    addBuff(buff);
}

Gepard::~Gepard()
{
}



//通常攻撃  
void Gepard::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s]通常攻撃\n", status.name.c_str());
    Damage d;
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float basicTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    // 遺物の処理
    // 光円錐の処理
    lightCone->onFirstBasicLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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

    
    if(!target.isTargetable())
    {
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        // ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; ++i)
        {
            switch(i)
            {
                case 0: {basicTrajectory = mTable.Gepard_BasicTrajectoryTable.Get() * 0.50f; printf("Basic Trajectory: %f\n", basicTrajectory); break;}
                case 1: {basicTrajectory = mTable.Gepard_BasicTrajectoryTable.Get() * 0.50f; printf("Basic Trajectory: %f\n", basicTrajectory); break;}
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
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_ICE, id);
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
    resetEnemyFirstToughness(ctx);
}



void Gepard::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] スキル:\n", status.name.c_str());
    Damage d;
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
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
    //EPの追加
    gainEP(30.0f);

    

    if(!target.isTargetable())
    {
        //ログの記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillHitCount; ++i)
        {
            switch(i)
            {
                case 0: {skillTrajectory = mTable.Gepard_SkillTrajectoryTable.Get() * 0.15f; printf("Skill Trajectory: %f\n", skillTrajectory); break;}
                case 1: {skillTrajectory = mTable.Gepard_SkillTrajectoryTable.Get() * 0.35f; printf("Skill Trajectory: %f\n", skillTrajectory); break;}
                case 2: {skillTrajectory = mTable.Gepard_SkillTrajectoryTable.Get() * 0.50f; printf("Skill Trajectory: %f\n", skillTrajectory); break;}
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
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 30.0f, ELEMENT_QUANTUM, id);
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastSkillLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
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
    resetEnemyFirstToughness(ctx);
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
    lightCone->onFirstUltimateShieldLightCone(ctx, targetCharacters, select);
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

    printf("[%s] 必殺技:\n", status.name.c_str());

    for(int i = 0; i < party.size(); i++)
    {
        applyUltimateShieldBuff(ctx, *party[i]);
    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastUltimateShieldLightCone(ctx, targetCharacters, select);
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
    mTable.Inititalize(&status);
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

void Gepard::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Gepard::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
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

void Gepard::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
}
