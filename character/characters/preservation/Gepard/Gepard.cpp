#include <cstdio>
#include <ctime>

#include "Gepard.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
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
    mDamageCalc.SetTable(&mTable);

    additional3AtkBoost = 0.35f;
    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    skillBaseHitRate = 0.65f;

    canApplyGiftForDeath = true;

    BasicAttackHitCount = 2; 
    SkillHitCount = 3;


    status.AdditionalAbility1_isOn = true;
    status.AdditionalAbility2_isOn = true;
    status.AdditionalAbility3_isOn = true;

}

void Gepard::applyGiftForDeathIfActive(BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_GEPARD_GIFT;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = 0.25f;
    buff.duration = -1;
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    addBuff(buff);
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
    //3ターン継続なので、シールドのバフを用意するかどうか検討中です。　buffidにはそれ関連のものは追加していない。
float shieldValue = mDamageCalc.ShieldValue_calc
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
    if(!isBuffIdActive(BUFFID_GEPARD_GIFT)) return;
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
    status.CurrentHp += status.MaxHp * mTable.Gepard_GiftTrajectoryTable.Get();
    Status_ClampHp(&status); //一応
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
}

void Gepard::applyAdditional1(BattleContext& ctx)
{
    if(!status.AdditionalAbility1_isOn) return;

}

//追加能力2
void Gepard::applyAdditional2(BattleContext& ctx)
{
    if(!status.AdditionalAbility2_isOn) return;
    gainEP(status.MaxEP);
}

void Gepard::applyAdditional3(BattleContext& ctx)
{
    if(!status.AdditionalAbility3_isOn) return;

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
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    // 遺物の処理
    // 光円錐の処理
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    // キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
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
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;

            //ログの記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, 20.0f, ELEMENT_ICE, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}



void Gepard::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] スキル:\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    //EPの追加
    gainEP(30.0f);

    if(!target.isTargetable())
    {
        //ログの記録
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillHitCount; ++i)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            //ログの記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, 30.0f, ELEMENT_QUANTUM, ctx );
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    
    float roll = RandomGen::getRandomFloat();
    bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(skillBaseHitRate, status.EffectHit, target.status.EffectRes, 0.0f));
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
    lightcone->onFirstUltimateShieldlightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onFirstSkillShieldCharacter(targetCharacters, ctx, select);
    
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
    lightcone->onLastUltimateShieldlightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onLastUltimateShieldCharacter(targetCharacters, ctx, select);
}

void Gepard::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
    applyGiftForDeathIfActive(ctx);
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
    if(isBuffIdActive(BUFFID_GEPARD_ADDITIONAL3))
    {
        BuffEntry* buff = getBuff(BUFFID_GEPARD_ADDITIONAL3);
        removeBuffEffect(*buff);
    }
    applyAdditional3(ctx);
}

void Gepard::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::onInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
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

void Gepard::onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}
