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

    canApplyGiftForDeath = true;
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
    buff.value = mTable.getGiftForDeathIfActiveValue();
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
    buff.value = mTable.getSkillAdditionalDamageTrajectoryMultiplier();
    buff.duration = mTable.getSkillDebuffDuration(); 
    buff.durationType = DURATION_TYPE_SUSTAIN;
    target.removeBuffByBuffId(DEBUFFID_GEPARD_SKILL_FROZEN);
    target.addBuff(buff);
}

void Gepard::applyUltimateShieldBuff(BattleContext& ctx, Character& target)
{
    //3ターン継続なので、シールドのバフを用意するかどうか検討中です。　buffidにはそれ関連のものは追加していない。
float shieldValue = mDamageCalc.ShieldValue_calc
    (
        status.realDef, 
        mTable.getUltDefenseTrajectoryMultiplier(),
        mTable.getUltDefenseValueTrajectoryMultiplier(),
        status.shieldBoost
    );
    target.status.shield += shieldValue;
}

void Gepard::applyGiftForDeath(BattleContext& ctx)
{
    if(!isBuffIdActive(BUFFID_GEPARD_GIFT)) return;
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
    status.CurrentHp += status.MaxHp * mTable.getFollowUpTrajectoryMultiplier();
    Status_ClampHp(&status); //一応
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
}

void Gepard::applyAdditional1(BattleContext& ctx)
{
    if(!status.additionalAbility1_isOn) return;
    if(!(isBuffIdActive(BUFFID_GEPARD_ADDITIONAL1)))
    {
        BuffEntry buff;
        buff.sourceId = id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_GEPARD_ADDITIONAL1;
        buff.type = BUFF_AGGRO_UP; 
        buff.isOwnBuff = true;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = true;
        buff.value = mTable.getAdditional1();
        buff.duration = -1; 
        buff.durationType = DURATION_TYPE_FOREVER;
        removeBuffByBuffId(BUFFID_GEPARD_ADDITIONAL1);
        addBuff(buff);
    }

}

//追加能力2
void Gepard::applyAdditional2(BattleContext& ctx)
{
    if(!status.additionalAbility2_isOn) return;
    gainEP(status.maxEP);
}

void Gepard::applyAdditional3(BattleContext& ctx)
{
        if(!(isBuffIdActive(BUFFID_GEPARD_ADDITIONAL1)))
    {
        BuffEntry buff;
        buff.sourceId = id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_GEPARD_ADDITIONAL3;
        buff.type = BUFF_ATK_VALUE_UP; 
        buff.isOwnBuff = true;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = true;
        buff.value = status.realDef * mTable.getAdditional3();
        buff.duration = -1; 
        buff.durationType = DURATION_TYPE_FOREVER;
        
        addBuff(buff);
    }
    else
    {
        BuffEntry* buff = getCharacterBuff(BUFFID_GEPARD_ADDITIONAL1);
        removeBuffEffect(*buff);

        buff->value = status.realDef * mTable.getAdditional3();
        applyBuffEffect(*buff);
    }
  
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
    gainEP(mTable.getBasicAttackEP());

    
    if(!target.isTargetable())
    {
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        // ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getBasicAttackHitCount(); ++i)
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
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_ICE, ctx);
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
    gainEP(mTable.getSkillEP());

    if(!target.isTargetable())
    {
        //ログの記録
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getSkillHitCount(); ++i)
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
        reductionToughness(target, mTable.getSkillReduction(), ELEMENT_QUANTUM, ctx );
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
    bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(mTable.getSkillBaseHitRate(), status.EffectHit, target.status.effectRes, 0.0f));
    //凍結する
    if(isDebuffHit)
    {
        applySkillDebuffs(ctx, target);
    }

    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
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
    gainEP(mTable.getUltEP());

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
    applyAdditional3(ctx);
}

void Gepard::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Gepard::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Gepard::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void Gepard::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Gepard::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Gepard::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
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

void Gepard::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
}
