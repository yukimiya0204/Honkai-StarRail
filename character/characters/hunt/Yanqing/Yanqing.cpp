#include <cstdio>
#include <ctime>


#include "Yanqing.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"




Yanqing::Yanqing()
{
    //Character基底クラスのメンバを設定
    
    status.name = "Yanqing";
    id   = JsonLoader::nameToId(status.name);
    printf("[Yanqing コンストラクタ]id : %d\n", id);
    element = ELEMENT_ICE;
    path = PATH_THEHUNT;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);

}

void Yanqing::applyGiftBuffBySkill()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = BUFFID_YANQING_SOULSTEEL_SYNC;
    buff.type = BUFF_DEBUFF_MAX; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0;
    buff.duration = 1; 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    removeBuffByBuffId(BUFFID_YANQING_SOULSTEEL_SYNC);
    addBuff(buff);

}

void Yanqing::applyUltCritRateBuff()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_ULT_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getUltCritRateBuffValue();
    buff.duration = mTable.getUltCritRateBuffDuration(); 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    removeBuffByBuffId(BUFFID_YANQING_ULT_CRIT_RATE_UP);
    addBuff(buff);
}

void Yanqing::applyUltCritDmgBuff()
{
    if(this->isBuffIdActive(BUFFID_YANQING_ULT_CRIT_DMG_UP))
    {
        BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_ULT_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getUltCritDmgTrajectoryMultiplier();
    buff.duration = mTable.getUltCritDmgBuffDuration(); 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    removeBuffByBuffId(BUFFID_YANQING_ULT_CRIT_DMG_UP);
    addBuff(buff);
    }
}

void Yanqing::applyGiftCritRateBuff()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_GIFT_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getGiftCritRateTrajectoryMultiplier();
    buff.duration = mTable.getGiftCritRateBuffDuration(); 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_OWN_TURN;

    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP);
    addBuff(buff);
}

void Yanqing::applyGiftCritDmgBuff()
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_GIFT_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getGiftCritDmgTrajectoryMultiplier();
    buff.duration = mTable.getGiftCritDmgBuffDuration(); 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_OWN_TURN;

    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP);
    addBuff(buff);
}

float Yanqing::applyGift(float currentDmg, Enemy& target, BattleContext& ctx)
{
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    
    if((roll < mTable.getGiftFixedRateTrajectoryMultiplier()))
    {
        currentDmg = applyGiftFollowUpAttack(currentDmg, target, ctx);
        if(RandomGen::getRandomFloat() < giftBaseRate)
        {
            applyGiftFrozenDebuff(target, ctx);
        }
            return currentDmg;
    }
    else
    {
        return 0.0f;
    }
}


float Yanqing::applyGiftFollowUpAttack(float currentDmg, Enemy& target, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    if(!(roll < mTable.getGiftFixedRateTrajectoryMultiplier())) return currentDmg;
    int select = ctx.getEnemyIndex(&target);
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float followTrajectory = 0.0f;
    bool isCrit = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstFollowUpAttackCharacter(targetEnemies, ctx, select);

    gainEP(mTable.getFollowUpEP());

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "follow-up_total" );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "followup_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getFollowUpHitCount(); ++i)
        {    
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算　変更
            dmg = mDamageCalc.Damage(this, &target, FollowUp, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            // ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "follow-up_total" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }

        //靭性削り
        reductionToughness(target, mTable.getFollowUpReduction(), ELEMENT_ICE, ctx);
    }

    //遺物の処理

    //光円錐の処理
    lightcone->onLastFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastFollowUpAttackCharacter(targetEnemies, ctx, select);
    return dmg_total;
}

void Yanqing::applyGiftFrozenDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_YANQING_GIFT_FROZEN;
    buff.type = DEBUFF_FROZEN; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = mTable.getGiftAdditionalTrajectoryMultiplier();
    buff.duration = mTable.getGiftFrozenDebuffDuration(); 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_SUSTAIN;

    target.removeBuffByBuffId(DEBUFFID_YANQING_GIFT_FROZEN);
    target.addBuff(buff);
}

void Yanqing::resetBuffOnHit()
{
    removeBuffByBuffId(BUFFID_YANQING_SOULSTEEL_SYNC);
    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP);
    removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP);
}

//追加能力１　いったん　デバック待ち
void Yanqing::applyAdditional1(Enemy& target, BattleContext& ctx)
{
    for(int i = 0; i < target.weakCount; ++i)
    {
        if(target.weakList[i] == ELEMENT_ICE)
        {
            break;
        }else if(i == target.weakCount--)
        {
            return;
        }
    }
    bool isCrit = false;
    float dmg = 0.0f;

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "additional_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg), this, "additional_total", ctx);
    }
    else
    {
        // 乱数生成の初期化
        isCrit = isCritical();
        //ダメージ計算
        dmg = mDamageCalc.Damage(this, &target, Additional1, -1, isCrit, 0.0f, 0.0f, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "additional_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg), this, "additional_total", ctx);
    }
}

void Yanqing::applyAdditional2()
{
    BuffEntry buff = {};
     buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_YANQING_ADDITIONAL2;
    buff.type = BUFF_EFFECT_RES_UP; 
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = mTable.getAdditional2Value();
    buff.duration = -1; 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    removeBuffByBuffId(BUFFID_YANQING_ADDITIONAL2);
    addBuff(buff);
}

void Yanqing::applyAdditional3()
{

    BuffEntry buff = {};
    buff.sourceId = id; 
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_YANQING_ADDITIONAL3;
    buff.type = BUFF_SPD_UP; 
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getGiftAdditionalTrajectoryMultiplier();
    buff.duration = mTable.getAdditional3Duration(); 
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    //バフを適用
    removeBuffByBuffId(DEBUFFID_YANQING_ADDITIONAL3);
    addBuff(buff);
}

Yanqing::~Yanqing()
{
    //何もしない
}


void Yanqing::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 通常攻撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);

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
        for(int i = 0; i < mTable.getBasicAttackHitCount(); i++)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算　変更
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り 
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_ICE, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        //追撃攻撃の処理
        dmg_total += applyGiftFollowUpAttack(dmg_total, target, ctx);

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

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}


void Yanqing::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 戦闘スキル\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    //EPの追加　変更
    gainEP(mTable.getSkillEP());

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getSkillHitCount(); i++) 
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算 変更
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, mTable.getSkillReduction(), ELEMENT_ICE, ctx); 
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        //追撃攻撃の処理
        dmg_total += applyGiftFollowUpAttack(dmg_total, target, ctx);
        
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    applyGiftBuffBySkill();
    applyAdditional2();
    
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

}

void Yanqing::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Yanqing::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 奥義：\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimatelightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);
    applyUltCritRateBuff();
    applyUltCritDmgBuff(); //isBuffIdActiveの中身を記述
    //EPの消費と追加
    consumeEP();
    gainEP(mTable.getUltEP());


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "ultimate_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    else
    {
        //乱数生成の初期化
        isCrit = isCritical();
        //ダメージ計算 変更
        dmg = mDamageCalc.Damage(this, &target, Ultimate, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;
        
        //靭性削り
        reductionToughness(target, mTable.getUltReduction(), ELEMENT_ICE, ctx);

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "ultimate_total" );
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    //遺物の処理    

    //光円錐の処理
    lightcone->onLastUltimatelightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastUltimateCharacter(targetEnemies, ctx, select);

    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}

void Yanqing::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Yanqing::onBattleStart(BattleContext& ctx)
{
}

void Yanqing::onAlive(BattleContext& ctx)
{
}

void Yanqing::onDead(BattleContext& ctx)
{
}

void Yanqing::onTurnStart(BattleContext& ctx)
{
    if(!isBuffIdActive(BUFFID_YANQING_SOULSTEEL_SYNC))
    {
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP); // 会心率
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP); // 会心ダメージ
        removeBuffByBuffId(BUFFID_YANQING_ADDITIONAL2); 
    }
}

void Yanqing::onMyTurnStart(BattleContext& ctx)
{
}

void Yanqing::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onTurnEnd(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    if(!isBuffIdActive(BUFFID_YANQING_SOULSTEEL_SYNC))
    {
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_RATE_UP); // 会心率
        removeBuffByBuffId(BUFFID_YANQING_GIFT_CRIT_DMG_UP); // 会心ダメージ
        removeBuffByBuffId(BUFFID_YANQING_ADDITIONAL2); 
    }
}

void Yanqing::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Yanqing::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Yanqing::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void Yanqing::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
    applyAdditional3();
}

void Yanqing::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Yanqing::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Yanqing::onTakeDamaged(Enemy& enemy, BattleContext& ctx, int select)
{
    //ダメージを受けたときにスキルのバフを解除する
    resetBuffOnHit();
}
void Yanqing::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}


