#include <cstdio>
#include <ctime>


#include "Kafka.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"

Kafka::Kafka()
{
    //Character基底クラスのメンバを設定
    
    status.name = "Kafka";
    id   = JsonLoader::nameToId(status.name);
    printf("[Kafka コンストラクタ]id : %d\n", id);
    element = ELEMENT_LIGHTNING;
    path = PATH_NIHILITY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);

    giftMaxStack = mTable.getGiftMaxStack();
    giftCurrentStack = 0;

}

Kafka::~Kafka()
{
    //何もしない
}

float Kafka::applySkillDoTDebuff(Enemy& target, BattleContext& ctx, const std::string& type)
{
    float doTTrajectory = 0.0f;
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    if(type == "main")
    {
        // メインターゲットに対して持続ダメージ系デバフを発動させる処理
        doTTrajectory = mTable.getSkillDoTTrajectoryMultiplier();
    }
    else if(type == "adjacent")
    {
        // 隣接ターゲットに対して持続ダメージ系デバフを発動させる処理
        doTTrajectory = mTable.getSkillDoTAdjacentTrajectoryMultiplier();
    }

   for(auto& buff : target.buffs)
    {
        if(buff.isDoT && buff.isSkill && !buff.isImmobile)
        {
            dmg = target.SkillDoTDmg(ctx, buff, this) * doTTrajectory;
        }
        else if(buff.isDoT && !buff.isImmobile) 
        {
            dmg = target.DoTDmg(ctx, buff, this) * doTTrajectory;
        }
        dmg_total += dmg;
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "dot" );
    }   
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "dot_total" );

    return dmg_total;
}


float Kafka::applyUlt(Enemy& target, BattleContext& ctx)
{
    float roll = mDamageCalc.DebuffHitRate_calc(mTable.getUltBaseRate(), status.EffectHit, 
        target.status.EffectRes, target.status.Shock_RES);
    if(RandomGen::getRandomFloat() < roll)
    {
        applyUltDoTDebuff(target, ctx);
    }
    return applyUltDoT(target, ctx);
}

void Kafka::applyUltDoTDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_KAFKA_ULT_SHOCK;
    buff.type = DEBUFF_SHOCK; // ウルトの行動遅延デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = mTable.getUltDoTQuickDebuffTrajectoryMultiplier();
    buff.duration = mTable.getUltDoTDebuffDuration(); 
    buff.durationType = DURATION_TYPE_TURN;

    target.removeBuffByBuffId(DEBUFFID_KAFKA_ULT_SHOCK);
    target.addBuff(buff);
}


float Kafka::applyUltDoT(Enemy& target, BattleContext& ctx)
{
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    for(auto& buff : target.buffs)
    {
        if(buff.isDoT && buff.isSkill && !buff.isImmobile)
        {
            dmg = target.SkillDoTDmg(ctx, buff, this) * mTable.getUltDoTQuickDebuffTrajectoryMultiplier();
        }
        else if(buff.isDoT && !buff.isImmobile) 
        {
            dmg = target.DoTDmg(ctx, buff, this) * mTable.getUltDoTQuickDebuffTrajectoryMultiplier();        }
        dmg_total += dmg;
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "dot" );
    }   
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "dot_total" );

    return dmg_total;
}

void Kafka::applyFollowUpDoTDebuff(Enemy& target, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id; // アタッカーのIDを設定
    buff.uniqueId = -1;
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_KAFKA_ULT_SHOCK;
    buff.type = DEBUFF_SHOCK; // ウルトの行動遅延デバフのタイプを設定
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = true;
    buff.value = mTable.getUltDoTQuickDebuffTrajectoryMultiplier();
    buff.duration = mTable.getFollowUpDoTDebuffDuration(); 
    buff.durationType = DURATION_TYPE_TURN;

    target.removeBuffByBuffId(DEBUFFID_KAFKA_ULT_SHOCK);
    target.addBuff(buff);
}

void Kafka::applyAdditional1(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    for(auto& member : party)
    {
        if(member == this || !member->isAlive()) continue;
        if(member->isBuffIdActive(BUFFID_KAFKA_ADDITIONAL1))
        {
            if(member->status.EffectHit < mTable.getAdditional1Thershold())
            {
                member->removeBuffByBuffId(BUFFID_KAFKA_ADDITIONAL1);                    
            }
        }
        else
        {   
            if(member->status.EffectHit >= mTable.getAdditional1Thershold())
            {
                BuffEntry buff = {};
                buff.sourceId = id; // アタッカーのIDを設定
                buff.uniqueId = -1;
                buff.either = BUFF;
                buff.buffId = BUFFID_KAFKA_ADDITIONAL1;
                buff.type = BUFF_ATK_UP; // 追加能力1のタイプを設定
                buff.isOwnBuff = true;
                buff.isChar = true;
                buff.isSkill = true;
                buff.value = mTable.getAdditional1Value(); // 必要に応じて値を設定
                buff.duration = -1; 
                buff.durationType = DURATION_TYPE_FOREVER;

            member->addBuff(buff);
            }
        }
        
    }
}

void Kafka::applyAdditional2(Enemy& target, BattleContext& ctx)
{
    if(target.isBuffTypeActive(DEBUFF_SHOCK))
    {
        gainEP(mTable.getAdditional2EP());
    }
}

void Kafka::applyAdditional3GiftStackRefresh()
{
    if(giftCurrentStack < giftMaxStack)
        giftCurrentStack += mTable.getAdditional3RefreshValue();
}

void Kafka::applyAdditional3(Enemy& target, BattleContext& ctx)
{
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    for(auto& buff : target.buffs)
    {
        if(buff.isDoT && buff.isSkill && !buff.isImmobile)
        {
            dmg = target.SkillDoTDmg(ctx, buff, this) * mTable.getAdditional3QuickDebuff();
        }
        else if(buff.isDoT && !buff.isImmobile) 
        {
            dmg = target.DoTDmg(ctx, buff, this) * mTable.getAdditional3QuickDebuff();
        }
        dmg_total += dmg;
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg), "CtoE", "dot" );
    }   
    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "dot_total" );

    target.takeDamage(static_cast<int>(dmg_total), this, "ult_dot", ctx);
}


void Kafka::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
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
    gainEP(mTable.getBasicAttackEP());
    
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
            // ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り 
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_LIGHTNING, ctx);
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

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}


void Kafka::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 戦闘スキル\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Enemy*> AdjacentTargets = ctx.getAdjacentTargets(&target, std::find(enemies.begin(), enemies.end(), &target) - enemies.begin());
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;  
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;

    targetEnemies.insert(targetEnemies.end(), AdjacentTargets.begin(), AdjacentTargets.end());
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
            isCrit = isCritical();
            dmg = mDamageCalc.Damage(this, &target, AttackType::Skill, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg + applySkillDoTDebuff(target, ctx, "main");
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
    }
    //靭性削り
    reductionToughness(target, mTable.getSkillReduction(), ELEMENT_LIGHTNING, ctx); 
        
    //ダメージを与える
    target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    //遺物の処理
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理

    for(Enemy* t : AdjacentTargets)
    {
        lightcone->onFirstInspectEnemylightcone(ctx, t, id);
        dmg_personal = 0.0f;
        if(!t->isTargetable())
        {
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), false, 0, "CtoE", "skill_total" );
            t->takeDamage(0, this, "skill_total", ctx);
        }
        else
        {
            for(int i = 0; i < mTable.getSkillHitCount(); i++)
            {
                isCrit = isCritical();
                dmg = mDamageCalc.Damage(this, t, Skill_Adjacent, i, isCrit, 0.0f, 0.0f, ctx);
                dmg_personal += dmg + applySkillDoTDebuff(*t, ctx, "adjacent");
                dmg_total += dmg_personal;
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
                lightcone->onCriticalHitlightcone(ctx, t, isCrit, id);
            }

            reductionToughness(*t, mTable.getSkillReduction(), ELEMENT_LIGHTNING, ctx); 
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }

        //敵1体に対しての処理
        //遺物の処理
        //光円錐の処理
        lightcone->onLastInspectEnemylightcone(ctx, t, id);
        //キャラの処理
        applySkillDoTDebuff(*t, ctx, "adjacent");
    }

    //遺物の処理

    //光円錐の処理
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

}

void Kafka::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Kafka::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 奥義：\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.insert(targetEnemies.end(), enemies.begin(), enemies.end());

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimatelightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);
    //EPの消費と追加
    consumeEP();
    gainEP(mTable.getUltEP());


    for(auto& enemy : enemies)
    {
        lightcone->onFirstInspectEnemylightcone(ctx, enemy, id);
        dmg_personal = 0.0f;
        if(!enemy->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), false, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
        else
        {
            //乱数生成の初期化
            isCrit = isCritical();

            //ダメージ計算 変更
            dmg = mDamageCalc.Damage(this, enemy, Ultimate, 0, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            dmg_personal = dmg + applyUltDoT(*enemy, ctx);
            
            //靭性削り
            reductionToughness(*enemy, mTable.getUltReduction(), ELEMENT_LIGHTNING, ctx);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(enemy), isCrit, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            lightcone->onCriticalHitlightcone(ctx, enemy, isCrit, id);

            //ダメージを与える
            enemy->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
        //敵１体の処理
        //遺物の処理
        //光円錐の処理
        lightcone->onLastInspectEnemylightcone(ctx, enemy, id);
        //キャラの処理
    }

    //遺物の処理    

    //光円錐の処理
    lightcone->onLastUltimatelightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastUltimateCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
}


void Kafka::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
}

void Kafka::applyFollowUp(Enemy& target, BattleContext& ctx, int select)
{
    if(giftCurrentStack >= giftMaxStack || giftCurrentStack < 0) return;
    giftCurrentStack--;

    printf("[%s] 追撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstFollowUpAttackCharacter(targetEnemies, ctx, select);
    applyUltDoTDebuff(target, ctx);

    //EPの追加
    gainEP(mTable.getFollowUpEP());

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "followUp_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getFollowUpHitCount(); i++)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算　変更
            dmg = mDamageCalc.Damage(this, &target, FollowUp, i , isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "follow-up" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り 
        reductionToughness(target, mTable.getFollowUpReduction(), ELEMENT_LIGHTNING, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "follow_up_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightcone->onLastFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);

    //キャラの処理
    onLastFollowUpAttackCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Kafka::onBattleStart(BattleContext& ctx)
{
}

void Kafka::onAlive(BattleContext& ctx)
{
}

void Kafka::onDead(BattleContext& ctx)
{
}

void Kafka::onTurnStart(BattleContext& ctx)
{
}

void Kafka::onMyTurnStart(BattleContext& ctx)
{
    giftCurrentStack += mTable.getGiftRefreshStack();
    if(giftCurrentStack > giftMaxStack) giftCurrentStack = giftMaxStack;
}

void Kafka::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Kafka::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Kafka::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
    if(giftCurrentStack > 0)
    {
        giftCurrentStack--;
        applyFollowUp(*targets[select], ctx, select);
    }
}

void Kafka::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void Kafka::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Kafka::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Kafka::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Kafka::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

void Kafka::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}
