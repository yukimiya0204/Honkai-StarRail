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

void Gepard::applyGiftForDeathIfActive()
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


void Gepard::applySkillDebuffs(Enemy& target)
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

void Gepard::applyUltimateShieldBuff(Character& target)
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

void Gepard::applyGiftForDeath()
{
    if(!isBuffIdActive(BUFFID_GEPARD_GIFT)) return;
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
    status.CurrentHp += status.MaxHp * mTable.getFollowUpTrajectoryMultiplier();
    Status_ClampHp(&status); //一応
    printf("[%s]体力 %d/ 最大体力 %d\n", status.name.c_str(), status.CurrentHp, status.MaxHp);
}

void Gepard::applyAdditional1()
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
void Gepard::applyAdditional2()
{
    if(!status.additionalAbility2_isOn) return;
    gainEP(status.maxEP);
}

void Gepard::applyAdditional3()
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
void Gepard::useBasicAttack(Enemy& target, int select)
{
    printf("[%s]通常攻撃\n", status.name.c_str());
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    // 遺物の処理
    // 光円錐の処理
    lightcone->onFirstBasiclightcone(targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(&target, id);
    // キャラの処理
    onFirstBasicCharacter(targetEnemies, select);
    //EPの追加
    gainEP(mTable.getBasicAttackEP());

    
    if(!target.isTargetable())
    {
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        // ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total");
    }
    else
    {
        for(int i = 0; i < mTable.getBasicAttackHitCount(); ++i)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f);
            dmg_total += dmg;

            //ログの記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(&target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_ICE);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total");
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastBasiclightcone(targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(&target, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness();
}



void Gepard::useSkill(Enemy& target, int select)
{
    printf("[%s] スキル:\n", status.name.c_str());
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(&target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, select);
    //EPの追加
    gainEP(mTable.getSkillEP());

    if(!target.isTargetable())
    {
        //ログの記録
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total");
    }
    else
    {
        for(int i = 0; i < mTable.getSkillHitCount(); ++i)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f);
            dmg_total += dmg;
            //ログの記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(&target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, mTable.getSkillReduction(), ELEMENT_QUANTUM);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total");
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkilllightcone(targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(&target, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, select);
    
    float roll = RandomGen::getRandomFloat();
    bool isDebuffHit = (roll < mDamageCalc.DebuffHitRate_calc(mTable.getSkillBaseHitRate(), status.EffectHit, target.status.effectRes, 0.0f));
    //凍結する
    if(isDebuffHit)
    {
        applySkillDebuffs(target);
    }

    //この先固定の処理
    checkTargetableForEnemies(targetEnemies);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness();
}

void Gepard::useSkillToCharacter(Character& target, int select)
{
}

void Gepard::useUltimate(Enemy& target, int select)
{
}

void Gepard::useUltimateToCharacter(Character& target, int select) 
{
    std::vector<Character*> party = g_ctx->getParty();
    std::vector<Character*> targetCharacters;
    targetCharacters.insert(targetCharacters.end(), party.begin(), party.end());

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimateShieldlightcone(targetCharacters, select, id);
    //キャラの処理
    onFirstSkillShieldCharacter(targetCharacters, select);
    
    //EPの追加と消費
    consumeEP();
    gainEP(mTable.getUltEP());

    printf("[%s] 必殺技:\n", status.name.c_str());

    for(int i = 0; i < party.size(); i++)
    {
        applyUltimateShieldBuff(*party[i]);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimateShieldlightcone(targetCharacters, select, id);
    //キャラの処理
    onLastUltimateShieldCharacter(targetCharacters, select);
}

void Gepard::onBattleStart()
{
    mTable.Inititalize(&status);
    applyGiftForDeathIfActive();
}

void Gepard::onAlive()
{
}

void Gepard::onDead()
{
    applyGiftForDeath();
}

void Gepard::onTurnStart()
{
}

//ターンの初めにジェパードの攻撃力を修正する
void Gepard::onMyTurnStart()
{
    applyAdditional3();
}

void Gepard::onMyTurnEnd(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onTurnEnd(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onInspectEnemy(Enemy& target, Character& source, int select)
{
}

void Gepard::onOwnInspectEnemy(Enemy& target, int select)
{
}

void Gepard::onInspectEnemyEnd(Enemy& target, Character& source, int select)
{
}

void Gepard::onOwnInspectEnemyEnd(Enemy& target, int select)
{
}

void Gepard::onAttack(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnAttack(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onAttackEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnAttackEnd(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnBasicAttackStart(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onSkillStart(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnSkillStart(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onSkillEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnSkillEnd(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, int select)
{
}

void Gepard::onOwnSkillToCharacterStart(std::vector<Character*>& targets, int select)
{
}

void Gepard::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, int select)
{
}

void Gepard::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, int select)
{
}

void Gepard::onUltimateStart(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnUltimateStart(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnUltimateEnd(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, int select)
{
}

void Gepard::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, int select)
{
}

void Gepard::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, int select)
{
}

void Gepard::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, int select)
{
}

void Gepard::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnFollowUpAttack(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Gepard::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, int select)
{
}

void Gepard::onCriticalHit(Enemy& target, Character& source)
{
}

void Gepard::onOwnCriticalHit(Enemy& target)
{
}

void Gepard::onHealStart(std::vector<Character*>& targets, Character& source, int select)
{
}

void Gepard::onHealEnd(std::vector<Character*>& targets, Character& source, int select)
{
}

void Gepard::onHealedStart(Character& source, std::vector<Character*>& targets, int select)
{
}

void Gepard::onHealedEnd(Character& source, std::vector<Character*>& targets, int select)
{
}

void Gepard::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, int select)
{
}

void Gepard::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, int select)
{
}

void Gepard::onTakeDamaged(Enemy& target, int select)
{
}

void Gepard::onEnemyKilled(Enemy& target, int select)
{
}

void Gepard::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, Element element)
{
}
