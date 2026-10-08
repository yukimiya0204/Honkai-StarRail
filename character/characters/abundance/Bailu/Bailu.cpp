#include <cstdio>
#include <ctime>

#include "Bailu.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"

Bailu::Bailu()
{
    //Character基底クラスのメンバを設定
    status.name = "Bailu";
    id   = JsonLoader::nameToId(status.name);
    element = ELEMENT_LIGHTNING;
    path = PATH_ABUNDANCE;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    mTable.Inititalize(&status);

    SkillHitCount = 2;
    SkillHealMultiplier = 0.15f;

    canApplyGiftForDeath = true;

    AdditionalAbility1_isOn = true;
    AdditionalAbility2_isOn = true;
    AdditionalAbility3_isOn = true;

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
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = healAmountByUltBuff(status.MaxHp); 
    buff.duration = 2; 
    buff.stack = -1;
    buff.ableCount = getAdditional2();
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 反撃バフが適用されました。\n", status.name.c_str());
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
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f; 
    buff.duration = 2; 
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 最大HP上昇バフが適用されました。\n", status.name.c_str());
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
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f; 
    buff.duration = -1; 
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    printf("[%s] 移行バフが適用されました。\n", status.name.c_str());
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
    
    //EPの追加
    gainEP(20.0f);


    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    if(!target.isTargetable())
    {
        //ログに追加
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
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
        dmg = mDamageCalc.Damage(status, target.status, 
            Basic, id, target.id, target.enemy_id,
            target.buffs, -1, isCrit, ctx);
        dmg_total += dmg;

        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
        }

        //ログに追加
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);   
    }
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    
    //遺物の処理
    //光円錐の処理
    lightCone->onLastBasicLightCone(ctx, targetEnemies, select);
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
    printf("[%s]スキル使用\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Character*> targetCharacters;
    targetCharacters.push_back(&target);
    //遺物の処理
    //光円錐の処理
    lightCone->onFirstSkillHealLightCone(ctx, targetCharacters, select);
    //キャラの処理
    onHealStart(targetCharacters, ctx, select);
    target.onHealedStart(*this, targetCharacters, ctx, select);
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this && party[i] != &target)
        {
            party[i]->onSkillToCharacterStart(targetCharacters, ctx, select);
            party[i]->onOutSiderHealStart(*this, targetCharacters, ctx, select);
        }
    }
    //EPの追加
    gainEP(30.0f); 

    
    //回復量の計算
    float healAmount = status.MaxHp * mTable.Bailu_SkillTrajectoryTable.Get() + mTable.Bailu_SkillValueTrajectoryTable.Get();
    printf("[%s]回復量: %f\n", status.name.c_str(), healAmount);
    target.heal(healAmount);
    //キャラの処理
    if(target.status.CurrentHp >= target.status.MaxHp)
    {
        applyAdditional1(target, ctx);
    }
    //ログに追加
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(healAmount), "CtoC", "heal" );
    //遺物の処理
    //光円錐の処理
    //キャラの処理

    for(int i = 0; i < SkillHitCount; ++i)
    {
        //回復量を計算
        healAmount *= 1.0f - SkillHealMultiplier;
        printf("[%s]回復量: %f\n", status.name.c_str(), healAmount);
        int idx = RandomGen::getRandomInt(0, party.size() - 1);
        std::vector<Character*> healedTargets;
        healedTargets.push_back(party[idx]);
        party[idx]->heal(healAmount);

        //キャラの処理
        party[idx]->onHealedStart(*this, healedTargets, ctx, select);
        for(int i = 0; i < party.size(); i++)
        {
            if(party[i] != this && party[i] != party[idx])
            {
                party[i]->onOutSiderHealStart(*this, healedTargets, ctx, select);
            }
        }

        if(party[idx]->status.CurrentHp >= party[idx]->status.MaxHp)
        {
            applyAdditional1(*party[idx], ctx);
        }

        //ログに追加
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(party[idx]), false, static_cast<int>(healAmount), "CtoC", "heal" );
        //遺物の処理
        //光円錐の処理
        //キャラの処理
        party[idx]->onHealedEnd(*this, healedTargets, ctx, select);
        for(int i = 0; i < party.size(); i++)
        {
            if(party[i] != this && party[i] != party[idx])
            {
                party[i]->onSkillToCharacterEnd(targetCharacters, ctx, select);
                party[i]->onOutSiderHealEnd(*this, healedTargets, ctx, select);
            }
        }
    }

    //遺物の処理
    //光円錐の処理
    lightCone->onLastSkillHealLightCone(ctx, targetCharacters, select);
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
    lightCone->onFirstUltimateHealLightCone(ctx, targetCharacters, select);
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

    
    printf("[%s]必殺技使用\n", status.name.c_str());

    //回復量の計算
    float healAmount = (status.MaxHp * mTable.Bailu_UltTrajectoryTable.Get() + mTable.Bailu_UltValueTrajectoryTable.Get())
        * (1.0f + status.HealingBoost);

    for(auto& member : party)
    {
        //キャラの処理
        onHealStart(targetCharacters, ctx, select);
        member->onHealedStart(*this, targetCharacters, ctx, select);
        for(auto& other : party)
        {
            if(other != this && other != member)
            {
                other->onOutSiderHealStart(*this, targetCharacters, ctx, select);
            }
        }
        
        member->heal(healAmount);

        //ログに追加
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(member), false, static_cast<int>(healAmount), "CtoC", "heal" );
        //遺物の処理
        //キャラの処理
        onHealEnd(targetCharacters, ctx, select);
        member->onHealedEnd(*this, targetCharacters, ctx, select);
        for(auto& other : party)
        {
            if(other != this && other != member)
            {
                other->onOutSiderHealEnd(*this, targetCharacters, ctx, select);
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
    lightCone->onLastUltimateHealLightCone(ctx, targetCharacters, select);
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
    mTable.Inititalize(&status);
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

void Bailu::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{   
}

void Bailu::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Bailu::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Bailu::onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bailu::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Bailu::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Bailu::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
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
    status.name.c_str(), dmg,
    status.CurrentHp, status.MaxHp);
}

void Bailu::onUltHeal(Character& target, BuffEntry& buff, BattleContext& ctx)
{
    if(buff.ableCount <= 0) return;
    buff.ableCount--;
    float healAmount = buff.value;
    target.heal(healAmount);
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&target), false, static_cast<int>(healAmount), "CtoC", "ult_heal" );

    if(target.status.CurrentHp >= target.status.MaxHp)
    {
        applyAdditional1(target, ctx);
    }
}

// 自身以外味方が死亡したときに１度だけ復活させる
void Bailu::applyGiftForDeath(Character& target, BattleContext& ctx)
{
        float healAmount = status.MaxHp * mTable.Bailu_GiftForDeathTrajectoryTable.Get() + mTable.Bailu_GiftForDeathValueTrajectoryTable.Get();
        target.heal(healAmount);
        canApplyGiftForDeath = false;
}

float Bailu::healAmountByUltBuff(float maxHp) const
{
    float result = maxHp * mTable.Bailu_GiftTrajectoryTable.Get() + mTable.Bailu_GiftValueTrajectoryTable.Get();
    printf("healAmountByUltBuff: %f\n", result);
    return result;
}



