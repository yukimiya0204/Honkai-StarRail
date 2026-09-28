#include <cstdio>
#include <ctime>

#include "Bailu.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"

Bailu::Bailu()
{
    //Character基底クラスのメンバを設定
    name = "Bailu";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_LIGHTNING;
    path = PATH_ABUNDANCE;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 1; //1~ 7
    SkillTrajectory = 1;//1~ 12
    UltTrajectory = 1;//1~ 12
    GiftTrajectory = 1;//1~ 12

    SkillHitCount = 2;
    SkillHealMultiplier = 0.15f;

    canApplyGiftForDeath = true;

    AdditionalAbility1_isOn = true;
    AdditionalAbility2_isOn = true;
    AdditionalAbility3_isOn = true;

}

float Bailu::BasicTrajectoryTable() const 
{
    const float table[] = {0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f};
    return table[BasicTrajectory - 1];
}

float Bailu::SkillTrajectoryTable() const 
{
    // 7.8%, 8.3%, 8.8%, 9.3%, 9.8%, 10.1%, 10.5%, 10.9%, 11.3%, 11.7%, 12.1%, 12.5%
    const float table[] = {0.078f, 0.083f, 0.088f, 0.093f, 0.098f, 0.101f, 0.105f, 0.109f, 0.113f, 0.117f, 0.121f, 0.125f};
    return table[SkillTrajectory - 1];
}

float Bailu::SkillValueTrajectoryTable() const 
{
    // 78, 124.8, 159.9, 195, 218.4, 241.8, 259.35, 276.9, 294.45, 312, 329.55, 347.1
    const float table[] = {78.0f, 124.8f, 159.9f, 195.0f, 218.4f, 241.8f, 259.35f, 276.9f, 294.45f, 312.0f, 329.55f, 347.1f};
    return table[SkillTrajectory - 1];
}

float Bailu::UltTrajectoryTable() const 
{
    // 9%, 9.5625%, 10.125%, 10.6875%, 11.25%, 11.7%, 12.15%, 12.6%, 13.05%, 13.5%, 13.95%, 14.4%
    const float table[] = {0.09f, 0.095625f, 0.10125f, 0.106875f, 0.1125f, 0.117f, 0.1215f, 0.126f, 0.1305f, 0.135f, 0.1395f, 0.144f};
    return table[UltTrajectory - 1];
}

float Bailu::UltValueTrajectoryTable() const 
{
    // 90, 144, 184.5, 225, 252, 279, 299.25, 319.5, 339.75, 360, 380.25, 400.5
    const float table[] = {90.0f, 144.0f, 184.5f, 225.0f, 252.0f, 279.0f, 299.25f, 319.5f, 339.75f, 360.0f, 380.25f, 400.5f};
    return table[UltTrajectory - 1];
}

float Bailu::GiftTrajectoryTable() const 
{
    // 3.6%, 3.825%, 4.05%, 4.275%, 4.5%, 4.68%, 4.86%, 5.04%, 5.22%, 5.4%, 5.58%, 5.76%
    const float table[] = {0.036f, 0.03825f, 0.0405f, 0.04275f, 0.045f, 0.0468f, 0.0486f, 0.0504f, 0.0522f, 0.054f, 0.0558f, 0.0576f};
    return table[GiftTrajectory - 1];
}

float Bailu::GiftValueTrajectoryTable() const 
{
    // 36, 57.6, 73.8, 90, 100.8, 111.6, 119.7, 127.8, 135.9, 144, 152.1, 160.2
    const float table[] = {36.0f, 57.6f, 73.8f, 90.0f, 100.8f, 111.6f, 119.7f, 127.8f, 135.9f, 144.0f, 152.1f, 160.2f};
    return table[GiftTrajectory - 1];
}

float Bailu::GiftForDeathTrajectoryTable() const 
{
    // 12%, 12.75%, 13.5%, 14.25%, 15%, 15.6%, 16.2%, 16.8%, 17.4%, 18%, 18.6%, 19.2%
    const float table[] = {0.12f, 0.1275f, 0.135f, 0.1425f, 0.15f, 0.156f, 0.162f, 0.168f, 0.174f, 0.18f, 0.186f, 0.192f};
    return table[GiftTrajectory - 1];
}

float Bailu::GiftForDeathValueTrajectoryTable() const 
{
    // 120, 192, 246, 300, 336, 372, 399, 426, 453, 480, 507, 534
    const float table[] = {120.0f, 192.0f, 246.0f, 300.0f, 336.0f, 372.0f, 399.0f, 426.0f, 453.0f, 480.0f, 507.0f, 534.0f};
    return table[GiftTrajectory - 1];
}

//生生バフを適用する。すでに持っていた時は継続ターン+1
void Bailu::applyUltBuff(Character& target, BattleContext& ctx)
{
    if(target.isBuffActive(BUFFID_BAILU_ULT_BUFF))
    {
        target.extendBuffDuration(BUFFID_BAILU_ULT_BUFF, 1);
        return;
    }
    else
    {
    BuffEntry buff;
    buff.sourceId = id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BAILU_ULT_BUFF; 
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = healAmountByUltBuff(status.MaxHp); 
    buff.duration = 2; 
    buff.stack = -1;
    buff.ableCount = getAdditional2();
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 反撃バフが適用されました。\n", name.c_str());
    target.addBuff(buff);
    }
    applyAdditional3(target, ctx);
}

// 回復したとき、味方の最大HPを超えたら、最大HP上昇のバフを付与する
void Bailu::applyAdditional1(Character& target, BattleContext& ctx)
{
    if(!AdditionalAbility1_isOn) return;
    BuffEntry buff;
    buff.sourceId = id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BAILU_GIFT_HP_UP;
    buff.type = BUFF_HP_UP;
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f; 
    buff.duration = 2; 
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 最大HP上昇バフが適用されました。\n", name.c_str());
    removeBuffByBuffId(BUFFID_BAILU_GIFT_HP_UP);
    target.addBuff(buff);
}

int Bailu::getAdditional2() const
{
    return AdditionalAbility2_isOn ? 3 : 2;
}

void Bailu::applyAdditional3(Character& target, BattleContext& ctx)
{
    if(!AdditionalAbility3_isOn) return;
     BuffEntry buff;
    buff.sourceId = id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BAILU_MIGRATION_UP;
    buff.type = BUFF_DMG_MIGRATION_UP;
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f; 
    buff.duration = -1; 
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    printf("[%s] 移行バフが適用されました。\n", name.c_str());
    removeBuffByBuffId(BUFFID_BAILU_MIGRATION_UP);
    target.addBuff(buff);
}

Bailu::~Bailu()
{
}



void Bailu::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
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
    //EPの追加
    gainEP(20.0f);

    Damage d;
    printf("[%s]通常攻撃\n", name.c_str());

    if(!target.isTargetable())
    {
        //ログに追加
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
    //敵が攻撃可能なとき
    else
    {
        //乱数の初期化と会心判定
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
            d.BaseDmg_calc(status.RealAtk, BasicTrajectoryTable(), 0.0f),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Basic_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level, target.status.RealDef, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Lightning_RES, status.Lightning_RES_PEN),
            d.DMGTaken_calc(target.status.Lightning_DMG_Taken, status.Basic_DMG_Taken),
            d.DMG_Mitigation_Multiplier(target.buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.status
        );
        dmg_total += dmg;

        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
        }

        //ログに追加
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
            "basic_total"
        );

        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, &target);
        }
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
            if(target.isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                   party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                    party[i]->lightCone->onCriticalHit(party[i], ctx);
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

void Bailu::useSkill(Enemy& target, BattleContext& ctx, int select)
{
}

void Bailu::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Character*> targetCharacters;
    targetCharacters.push_back(&target);
    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onSkill(this, ctx, targetEnemies);
        lightCone->onHeal(this, ctx);
    }
    //キャラの処理
    onHealStart(target, ctx);
    target.onHealedStart(*this, ctx);
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this && party[i] != &target)
        {
            party[i]->onSkillToCharacterStart(targetCharacters, ctx, select);
            party[i]->onOutSiderHealStart(target, ctx);
        }
    }
    //EPの追加
    gainEP(30.0f); 

    Damage d;
    printf("[%s]スキル使用\n", name.c_str());
    
    //回復量の計算
    float healAmount = status.MaxHp * SkillTrajectoryTable() + SkillValueTrajectoryTable();
    printf("[%s]回復量: %f\n", name.c_str(), healAmount);
    target.heal(healAmount);
    //キャラの処理
    if(target.status.CurrentHp >= target.status.MaxHp)
    {
        applyAdditional1(target, ctx);
    }
    //ログに追加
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
        this->name, target.name, static_cast<int>(healAmount), false,
        "CtoC",
        "heal"
    );
    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onHealEnd(this, &target, ctx);
    }
    //キャラの処理

    for(int i = 0; i < SkillHitCount; ++i)
    {
        //回復量を計算
        healAmount *= 1.0f - SkillHealMultiplier;
        printf("[%s]回復量: %f\n", name.c_str(), healAmount);
        int idx = RandomGen::getRandomInt(0, party.size() - 1);
        party[idx]->heal(healAmount);

        //キャラの処理
        party[idx]->onHealedStart(*this, ctx);
        for(int i = 0; i < party.size(); i++)
        {
            if(party[i] != this && party[i] != party[idx])
            {
                party[i]->onOutSiderHealStart(*party[idx], ctx);
            }
        }

        if(party[idx]->status.CurrentHp >= party[idx]->status.MaxHp)
        {
            applyAdditional1(*party[idx], ctx);
        }

        //ログに追加
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            party[idx]->status.MaxHp, party[idx]->status.CurrentHp,
            party[idx]->status.MaxToughness, party[idx]->status.Toughness,
            party[idx]->status.MaxEP, party[idx]->status.CurrentEP,
            party[idx]->status.MaxShield, party[idx]->status.Shield,
            this->name, party[idx]->name, static_cast<int>(healAmount), false,
            "CtoC",
            "heal"
        );
        //遺物の処理
        //光円錐の処理
        if(isSamePath) 
        {
            lightCone->onHealEnd(this, party[idx], ctx);
        }
        //キャラの処理
        party[idx]->onHealedEnd(*this, ctx);
        for(int i = 0; i < party.size(); i++)
        {
            if(party[i] != this && party[i] != party[idx])
            {
                party[i]->onSkillToCharacterEnd(targetCharacters, ctx, select);
                party[i]->onOutSiderHealEnd(*party[idx], ctx);
            }
        }
    }

    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onSkillEnd(this, ctx, targetEnemies);
    }
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onSkillEnd(targetEnemies, ctx, select);
        }
    }
}

void Bailu::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
}

void Bailu::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Character*> targetCharacters;
    for(auto& member : party)
    {
        targetCharacters.push_back(member);
    }
    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onUltimate(this, ctx, targetEnemies);
        lightCone->onHeal(this, ctx);
    }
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

    Damage d;
    printf("[%s]必殺技使用\n", name.c_str());

    //回復量の計算
    float healAmount = (status.MaxHp * UltTrajectoryTable() + UltValueTrajectoryTable())
        * (1.0f + status.HealingBoost);

    for(auto& member : party)
    {
        //キャラの処理
        onHealStart(*member, ctx);
        member->onHealedStart(*this, ctx);
        for(auto& other : party)
        {
            if(other != this && other != member)
            {
                other->onOutSiderHealStart(*member, ctx);
            }
        }
        
        member->heal(healAmount);

        //ログに追加
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            member->status.MaxHp, member->status.CurrentHp,
            member->status.MaxToughness, member->status.Toughness,
            member->status.MaxEP, member->status.CurrentEP,
            member->status.MaxShield, member->status.Shield,
            this->name, member->name, static_cast<int>(healAmount), false,
            "CtoC",
            "heal"
        );
        //遺物の処理
        //光円錐の処理
        if(isSamePath) 
        {
            lightCone->onHealEnd(this, member, ctx);
        }
        //キャラの処理
        onHealEnd(*member, ctx);
        member->onHealedEnd(*this, ctx);
        for(auto& other : party)
        {
            if(other != this && other != member)
            {
                other->onOutSiderHealEnd(*member, ctx);
            }
        }
        applyUltBuff(*member, ctx);
        if(member->status.CurrentHp >= member->status.MaxHp)
        {
            applyAdditional1(*member, ctx);
        }
    }
    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onUltimate(this, ctx, targetEnemies);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateToCharacterEnd(targetCharacters, ctx, select);
        }
    }
}

void Bailu::onBattleStart(BattleContext& ctx)
{
}

void Bailu::onAlive(BattleContext& ctx)
{
}

void Bailu::onDead(BattleContext& ctx)
{   
}

void Bailu::onTurnStart(BattleContext& ctx)
{   
}

void Bailu::onMyTurnStart(BattleContext& ctx)
{
}

void Bailu::onMyTurnEnd(BattleContext& ctx)
{
}

void Bailu::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{   
}

void Bailu::onHealStart(Character& target, BattleContext& ctx)
{
}

void Bailu::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Bailu::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Bailu::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Bailu::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Bailu::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Bailu::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}
    

void Bailu::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    applyBuffsByDamageTaken(*this, ctx);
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

void Bailu::onUltHeal(Character& target, BuffEntry& buff, BattleContext& ctx)
{
    if(buff.ableCount <= 0) return;
    buff.ableCount--;
    float healAmount = buff.value;
    target.heal(healAmount);
    BattleLog::addDamage
    (
        target.status.MaxHp, target.status.CurrentHp,
        target.status.MaxToughness, target.status.Toughness,
        target.status.MaxEP, target.status.CurrentEP,
        target.status.MaxShield, target.status.Shield,
        target.status.MaxHp, target.status.CurrentHp,
        target.status.MaxToughness, target.status.Toughness,
        target.status.MaxEP, target.status.CurrentEP,
        target.status.MaxShield, target.status.Shield,
        this->name, target.name, static_cast<int>(healAmount), false,
        "CtoC",
        "ult_heal"
    );

    if(target.status.CurrentHp >= target.status.MaxHp)
    {
        applyAdditional1(target, ctx);
    }
}

// 自身以外味方が死亡したときに１度だけ復活させる
void Bailu::applyGiftForDeath(Character& target, BattleContext& ctx)
{
        float healAmount = status.MaxHp * GiftForDeathTrajectoryTable() + GiftForDeathValueTrajectoryTable();
        target.heal(healAmount);
        canApplyGiftForDeath = false;
}

float Bailu::healAmountByUltBuff(float maxHp) const
{
    float result = maxHp * GiftTrajectoryTable() + GiftValueTrajectoryTable();
    printf("healAmountByUltBuff: %f\n", result);
    return result;
}





