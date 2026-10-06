#include <cstdio>
#include <ctime>
#include <random>

#include "Clara.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"

Clara::Clara()
{
    //Character基底クラスのメンバを設定
    status.name = "Clara";
    id   = JsonLoader::nameToId(status.name);
    element = ELEMENT_PHYSICAL;
    path = PATH_DESTRUCTION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);

    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    SecretTrajectory = false;//bool型

    CounterAttackDamageMultiplier = 0.0f; 

    BasicAttackHitCount = 1;
    SkillHitCount       = 4;

    applyTalentDmgMigrationBuff();//天賦のダメージ軽減を常時適用する
    applyAdditional3Buff();//追加能力３を常時適用する

    if(isBuffActive(BUFFID_CLARA_ADDITIONAL3))
    {
        CounterAttackDamageMultiplier = 0.30f; // 反撃ダメージ倍率　追加能力の3である。
    }
}



void Clara::applyUltDmgMigrationBuff() 
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_CLARA_DMG_MIGRATION_ULT;
    buff.type = BUFF_DMG_MIGRATION_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.Clara_UltDmgReduceTrajectoryTable.Get(); 
    buff.duration = 2; 
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] ダメージ移行バフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_DMG_MIGRATION_ULT);
    addBuff(buff);
}

void Clara::applyUltAggroUpBuff() 
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_CLARA_AGGRO_UP_ULT;
    buff.type = BUFF_AGGRO_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.20f; // アグロ +20%
    buff.duration = 2; 
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] アグロ上昇バフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_AGGRO_UP_ULT);
    addBuff(buff);
}

void Clara::applyTalentDmgMigrationBuff() 
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_CLARA_DMG_MIGRATION_TALENT;
    buff.type = BUFF_DMG_MIGRATION_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f; 
    buff.duration = -1; // 永続
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_FOREVER; // 永続
    printf("[%s] ダメージ移行バフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_DMG_MIGRATION_TALENT);
    addBuff(buff);
}

void Clara::applyCounterAttackStackBuff() 
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_CLARA_COUNTER_STACK;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.0f; 
    buff.duration = 2; 
    buff.stack = 2; // スタック数を1に設定
    buff.durationType = DURATION_TYPE_TURN; // ターン終了時に消える
    printf("[%s] 反撃スタックバフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_COUNTER_STACK);
    addBuff(buff);
}

void Clara::applyCounterAttackBuff(Enemy& target) 
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = DEBUFF;
    buff.buffId = DEBUFFID_CLARA_COUNTER_MARK;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.0f; 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; // 永続

    printf("[%s] 反撃バフが適用されました。\n", status.name.c_str());

    target.removeBuffByBuffId(DEBUFFID_CLARA_COUNTER_MARK);
    target.addBuff(buff);
}

void Clara::applyAdditional3Buff() 
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_CLARA_ADDITIONAL3;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.30f; 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; // 永続
    printf("[%s] 追加3バフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_ADDITIONAL3);
    addBuff(buff);
}


void Clara::useCounterAttack(Enemy& target, BattleContext& ctx, int select)
{
    
    Damage d;
    printf("[%s] 反撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    Enemy* e = &target;
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float counterTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(e);

    // 遺物の処理

    // 光円錐の処理
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    lightCone->onFirstFollowUpAttackLightCone(ctx, targetEnemies, select);
    // キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
        }
    }
    // EPの追加
    gainEP(5.0f);

    
    // 敵が攻撃可能でないとき
    if(!e->isTargetable())
    {   
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_total), "CtoE", "counter" );
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
    }
    // 敵が攻撃可能なとき
    else
    {
        counterTrajectory = mTable.Clara_GiftTrajectoryTable.Get();

        // 乱数の初期化と会心判定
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
            d.BaseDmg_calc(status.RealAtk, counterTrajectory, 0.0f),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, status.Follow_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(e->status.Level,
            status.Level, e->status.RealDef, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(e->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(e->status.Physical_DMG_Taken, status.Follow_DMG_Taken),
            d.DMG_Mitigation_Multiplier(e->buffs),
            d.BreakMulti_calc(e->status.Toughness),
            &e->status
        );
        dmg_total += dmg;

        //靭性削り
        if(!e->isToughnessBreak())
        {
            e->reduceToughness(ctx, 10.0f, ELEMENT_PHYSICAL, id);
        }

        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg_total), "CtoE", "counter" );

        lightCone->onCriticalHitLightCone(ctx, e, isCrit);
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
       
    }
    
    //遺物の処理

    // 光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, e);
    lightCone->onLastFollowUpAttackLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
        }
    }
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    if(e->isFirstToughnessBreak())
    {
        e->resetFirstToughness();
    }
}
        
        


void Clara::useCounterAttackByStack(Enemy& target, BattleContext& ctx, BuffEntry& buff)
{
    std::vector<Character*>& party = ctx.getParty();
    Enemy* e = &target;
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float counterTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(e);

    //隣接する敵を取得する
    int targetIndex = ctx.getEnemyIndex(e);
    std::vector<Enemy*>& adjacentEnemies = ctx.getAdjacentTargets(e, targetIndex);
    for(auto adjEnemy : adjacentEnemies)
    {
        targetEnemies.push_back(adjEnemy);
    }

    // 遺物の処理

    // 光円錐の処理
    lightCone->onFirstInspectEnemyLightCone(ctx, e);
    lightCone->onFirstFollowUpAttackLightCone(ctx, targetEnemies, ctx.getEnemyIndex(e));
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, targetIndex);
        }
    }

    if(buff.stack <= 0) // 反撃スタックが0の場合
    {
        printf("[%s] 反撃スタックが0のため、反撃を行えませんでした。\n", status.name.c_str());
        return ;
    }

    buff.stack -= 1; // スタックを1減らす

    // EPの追加
    gainEP(5.0f);

    Damage d;
    printf("[%s] 反撃（スタック）\n", status.name.c_str());


    // 敵が攻撃可能でないとき
    if(!e->isTargetable())
    {
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_total), "CtoE", "counter" );
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
    }
    // 敵が攻撃可能なとき
    else
    {   
        counterTrajectory = mTable.Clara_GiftTrajectoryTable.Get() + mTable.Clara_UltSvargTrajectoryTable.Get();

        // 乱数の初期化と会心判定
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
            d.BaseDmg_calc(status.RealAtk, counterTrajectory, 0.0f),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, status.Follow_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(e->status.Level,
            status.Level, e->status.RealDef, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(e->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(e->status.Physical_DMG_Taken, status.Follow_DMG_Taken),
            d.DMG_Mitigation_Multiplier(e->buffs),
            d.BreakMulti_calc(e->status.Toughness),
            &e->status
        );

        dmg_total += dmg;

        //靭性削り
        if(!e->isToughnessBreak())
        {
            e->reduceToughness(ctx, 10.0f, ELEMENT_PHYSICAL, id);
        }

        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg_total), "CtoE", "counter" );

        lightCone->onCriticalHitLightCone(ctx, e, isCrit);
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
        

        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightCone->onLastInspectEnemyLightCone(ctx, e);
        //キャラの処理
        //弱点撃破していたらfirstToughnessをリセット
        if(e->isFirstToughnessBreak())
        {
            e->resetFirstToughness();
        }
        

        //隣接する敵へのダメージ処理1
        for(auto adjacentEnemy : adjacentEnemies)
        {   
            lightCone->onFirstInspectEnemyLightCone(ctx, adjacentEnemy);
            
            float dmg_personal = 0.0f;
            isCritOnAttack = false;
            // 敵が攻撃可能でないとき
            if(!adjacentEnemy->isTargetable())
            {
                // ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(adjacentEnemy), false, static_cast<int>(dmg_personal), "CtoE", "counter" );
                //ダメージを与える
                adjacentEnemy->takeDamage(static_cast<int>(dmg_personal), this, "counter", ctx);
            }
            else
            {
                dmg_personal = DamageCalc.EnhancedFollowUpAdjacent_DamageCalc(
                    status, adjacentEnemy->status,
                    id, adjacentEnemy->id, adjacentEnemy->enemy_id,
                    buffs, HitCount,
                    isCrit, ctx);
                
                // ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(adjacentEnemy), isCrit, static_cast<int>(dmg), "CtoE", "counter" );
                lightCone->onCriticalHitLightCone(ctx, adjacentEnemy, isCrit);
            }
            //ダメージを与える
            adjacentEnemy->takeDamage(static_cast<int>(dmg_personal), this, "counter", ctx);

            //すべての敵に与えたダメージを合計する
            dmg_total += dmg_personal;

            //敵１体に対する処理
            //遺物の処理
            //光円錐の処理
            lightCone->onLastInspectEnemyLightCone(ctx, adjacentEnemy);
            //キャラの処理
            //弱点撃破していたらfirstToughnessをリセット
            for(auto& adjacentEnemy : targetEnemies)
            {
                if(adjacentEnemy->isFirstToughnessBreak())
                {
                    adjacentEnemy->resetFirstToughness();
                }
            }
        }
    }
    //すべての隣接する敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightCone->onLastFollowUpAttackLightCone(ctx, targetEnemies, ctx.getEnemyIndex(&target));
    //キャラの処理
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
}

Clara::~Clara()
{
    //何もしない
}


void Clara::useBasicAttack(Enemy& target, BattleContext& ctx, int select) 
{
    Damage d;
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
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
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
    gainEP(10.0f);
    //通常攻撃の処理


    //敵が攻撃可能でないとき
    if(target.isTargetable() == false)
    {
        //ログに記録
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
        dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, mTable.Clara_BasicTrajectoryTable.Get(), 0.0f),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, status.Basic_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level, target.status.RealDef, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(target.status.Physical_DMG_Taken, status.Basic_DMG_Taken),
            d.DMG_Mitigation_Multiplier(target.buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.status
        );
        dmg_total += dmg;
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_PHYSICAL, id);
        }
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理
       
    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    lightCone->onLastBasicLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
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



void Clara::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    for(auto e : enemies)  
    {
        targetEnemies.push_back(e);
    }

    //遺物の処理

    //光円錐の処理
    lightCone->onFirstSkillLightCone(ctx, targetEnemies, select);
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
    //スキルの処理
    Damage d;
    printf("[%s] スキル\n", status.name.c_str());

    for(auto e : enemies)
    {
        lightCone->onFirstInspectEnemyLightCone(ctx, e);

        float dmg_personal = 0.0f;
        //敵が攻撃可能でないとき
        if(!e->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }
        //敵が攻撃可能なとき
        else
        {
            skillTrajectry = mTable.Clara_SkillTrajectoryTable.Get() * 0.25f;
            //SkillHitCount回攻撃する  
            for(int i = 0; i < SkillHitCount; i++)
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
                    d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0.0f),
                    d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                    d.DamageCoefficient_calc(status.Physical_DMG_Boost, status.Skill_DMG_Boost),
                    d.WeakMultiplier(status.Weaken),
                    d.DamageCalc_defMultiplier(e->status.Level,
                    status.Level, e->status.RealDef, 0.0f, status.def_Ignore),
                    d.AttributeRes_calc(e->status.Physical_RES, status.Physical_RES_PEN),
                    d.DMGTaken_calc(e->status.Physical_DMG_Taken, status.Skill_DMG_Taken),
                    d.DMG_Mitigation_Multiplier(e->buffs),
                    d.BreakMulti_calc(e->status.Toughness),
                    &e->status
                );
                dmg_personal += dmg;
                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg), "CtoE", "skill" );

                lightCone->onCriticalHitLightCone(ctx, e, isCrit);
            }
            
            //MARKが付与されている場合、追加でダメージを与える
            if(BuffEntry* buff = searchBuff(DEBUFFID_CLARA_COUNTER_MARK, e); buff != nullptr)
            {  
                skillTrajectry = mTable.Clara_SkillSvargTrajectoryTable.Get() * 0.25f;
                
                for(int i = 0; i < SkillHitCount; i++)
                {
                    //乱数の初期化と会心判定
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
                        d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0.0f),
                        d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                        d.DamageCoefficient_calc(status.Physical_DMG_Boost, status.Skill_DMG_Boost),
                        d.WeakMultiplier(status.Weaken),
                        d.DamageCalc_defMultiplier(e->status.Level,
                        status.Level, e->status.RealDef, 0.0f, status.def_Ignore),
                        d.AttributeRes_calc(e->status.Physical_RES, status.Physical_RES_PEN),
                        d.DMGTaken_calc(e->status.Physical_DMG_Taken, status.Skill_DMG_Taken),
                        d.DMG_Mitigation_Multiplier(e->buffs),
                        d.BreakMulti_calc(e->status.Toughness),
                        &e->status
                    );
                    dmg_personal += dmg;
                    //ログに記録
                    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg), "CtoE", "skill" );

                    lightCone->onCriticalHitLightCone(ctx, e, isCrit);
                }
                
                //MARKを削除する
                if(buff->buffId == DEBUFFID_CLARA_COUNTER_MARK)
                {
                    e->removeBuffByBuffId(DEBUFFID_CLARA_COUNTER_MARK);
                }

            }
            //靭性削り
            if(!e->isToughnessBreak())
            {
                e->reduceToughness(ctx, 10.0f, ELEMENT_PHYSICAL, id);
            }
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }

        //すべての敵に与えたダメージを合計する
        dmg_total += dmg_personal;
        
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightCone->onLastInspectEnemyLightCone(ctx, e);
        //キャラの処理
        //弱点撃破していたらfirstToughnessをリセット
        if(e->isFirstToughnessBreak())
        {
            e->resetFirstToughness();
        }
    }
    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightCone->onLastSkillLightCone(ctx, targetEnemies, select);
    //キャラの処理
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

}

void Clara::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
   // 他のキャラクターにスキルを使用する場合の処理（ないので空でOK）  
}

void Clara::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*> targetCharacters;
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    targetCharacters.push_back(this);
    //遺物の処理
    
    //光円錐の処理
    lightCone->onFirstUltimateBuffLightCone(ctx, targetCharacters, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateStart(targetEnemies, ctx, select);
        }
    }

    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);

    //ウルトの処理
    applyUltDmgMigrationBuff();         //ダメージ軽減バフ
    applyUltAggroUpBuff();              //ヘイト値上昇バフ
    applyCounterAttackStackBuff();      //反撃スタックバフ

    //遺物の処理
    //光円錐の処理
    lightCone->onLastUltimateBuffLightCone(ctx, targetCharacters, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateEnd(targetEnemies, ctx, select);
        }
    }
}

void Clara::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
   // 他のキャラクターに必殺技を使用する場合の処理（ないので空でOK）  
}

void Clara::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
}

void Clara::onAlive(BattleContext& ctx)
{
}

void Clara::onDead(BattleContext& ctx)
{
}
void Clara::onTurnStart(BattleContext& ctx)
{
}

void Clara::onMyTurnStart(BattleContext& ctx)
{
}

void Clara::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) 
{
}
    


void Clara::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Clara::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Clara::onHealStart(Character& target, BattleContext& ctx)
{
}

void Clara::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Clara::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Clara::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Clara::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Clara::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Clara::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
    // 反撃スタックがある場合
    if(hasBuffStack(BUFFID_CLARA_COUNTER_STACK))
    {
        //スタックによる反撃を行う
        useCounterAttackByStack(target, ctx, getBuff(BUFFID_CLARA_COUNTER_STACK));
        return ;
    }
    
    {
        // 反撃スタックがない場合、通常の反撃を行う
        useCounterAttack(target, ctx, select);
        return ;
    }
}

//CharacterクラスのtakeDamageをオーバーライドする
void Clara::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Clara::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    //遺物の処理
    //光円錐の処理
    //キャラの処理

    if(dmg < 0) dmg = 0;

    //ダメージを受ける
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
    //キャラの処理
    applyCounterAttackBuff(*ctx.getEnemyById(id, enemy_id));            // 反撃マークを付与する
    onTakeDamaged(*ctx.getEnemyById(id, enemy_id), ctx, 0);             // 反撃処理を行う
    //光円錐の処理
    //遺物の処理
}

