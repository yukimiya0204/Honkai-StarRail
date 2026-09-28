#include <cstdio>
#include <ctime>
#include <random>

#include "Clara.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"

Clara::Clara()
{
    //Character基底クラスのメンバを設定
    name = "Clara";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_PHYSICAL;
    path = PATH_DESTRUCTION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 6; //1~ 7
    SkillTrajectory = 10;//1~ 12
    SkillSvargTrajectory = 10;
    UltDmgReduceTrajectory = 10;//1~ 12
    UltSvargTrajectory = 10;//1~ 12
    GiftTrajectory = 10;//1~ 12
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



float Clara::BasicTrajectoryTable() const 
{
    // Lv.1～Lv.7: 50%, 60%, 70%, 80%, 90%, 100%, 110%
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Clara::SkillTrajectoryTable() const 
{
    // Lv.1～Lv.12: 60, 66, 72, 78, 84, 90, 97.5, 105, 112.5, 120, 126, 132
    const float table[] = { 0.60f, 0.66f, 0.72f, 0.78f, 0.84f, 0.90f, 0.975f, 1.05f, 1.125f, 1.20f, 1.26f, 1.32f };
    return table[SkillTrajectory - 1];
}

float Clara::SkillSvargTrajectoryTable() const 
{
    // Lv.1～Lv.12: 60, 66, 72, 78, 84, 90, 97.5, 105, 112.5, 120, 126, 132
    const float table[] = { 0.60f, 0.66f, 0.72f, 0.78f, 0.84f, 0.90f, 0.975f, 1.05f, 1.125f, 1.20f, 1.26f, 1.32f };
    return table[SkillSvargTrajectory - 1];
}

float Clara::UltDmgReduceTrajectoryTable() const 
{
    // Lv.1～Lv.12: 15, 16, 17, 18, 19, 20, 21.25, 22.5, 23.75, 25, 26, 27
    const float table[] = { 0.15f, 0.16f, 0.17f, 0.18f, 0.19f, 0.20f, 0.2125f, 0.225f, 0.2375f, 0.25f, 0.26f, 0.27f };
    return table[UltDmgReduceTrajectory - 1];
}

float Clara::UltSvargTrajectoryTable() const 
{
    // Lv.1～Lv.12: 96, 102.4, 108.8, 115.2, 121.6, 128, 136, 144, 152, 160, 166.4, 172.8
    const float table[] = { 0.96f, 1.024f, 1.088f, 1.152f, 1.216f, 1.28f, 1.36f, 1.44f, 1.52f, 1.60f, 1.664f, 1.728f };
    return table[UltSvargTrajectory - 1];
}

float Clara::GiftTrajectoryTable() const 
{
    // Lv.1～Lv.12: 80, 88, 96, 104, 112, 120, 130, 140, 150, 160, 168, 176
    const float table[] = { 0.80f, 0.88f, 0.96f, 1.04f, 1.12f, 1.20f, 1.30f, 1.40f, 1.50f, 1.60f, 1.68f, 1.76f };
    return table[GiftTrajectory - 1];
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
    buff.value = UltDmgReduceTrajectoryTable(); 
    buff.duration = 2; 
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] ダメージ移行バフが適用されました。\n", name.c_str());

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
    printf("[%s] アグロ上昇バフが適用されました。\n", name.c_str());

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
    printf("[%s] ダメージ移行バフが適用されました。\n", name.c_str());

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
    printf("[%s] 反撃スタックバフが適用されました。\n", name.c_str());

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

    printf("[%s] 反撃バフが適用されました。\n", name.c_str());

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
    printf("[%s] 追加3バフが適用されました。\n", name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_ADDITIONAL3);
    addBuff(buff);
}


void Clara::useCounterAttack(Enemy& target, BattleContext& ctx, int select)
{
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
    if(isSamePath) 
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, e);
    }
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

    Damage d;
    printf("[%s] 反撃\n", name.c_str());

    // 敵が攻撃可能でないとき
    if(!e->isTargetable())
    {   
        // ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            e->status.MaxHp, e->status.CurrentHp,
            e->status.MaxToughness, e->status.Toughness,
            e->status.MaxEP, e->status.CurrentEP,
            e->status.MaxShield, e->status.Shield,
            this->name, e->name, static_cast<int>(dmg_total), false,
            "CtoE",
            "counter"
        );
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
    }
    // 敵が攻撃可能なとき
    else
    {
        counterTrajectory = GiftTrajectoryTable();  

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
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            e->status.MaxHp, math.sub(e->status.CurrentHp, static_cast<int>(dmg_total)),
            e->status.MaxToughness, e->status.Toughness,
            e->status.MaxEP, e->status.CurrentEP,
            e->status.MaxShield, e->status.Shield,
            this->name, e->name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "counter"
        );

        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, e);
        }

        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
       
    }
    //遺物の処理

    // 光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, e);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        if(e->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, e);
        if(!e->isAlive()) lightCone->onWarmerKill(this, ctx);
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(e->isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);  // 靭性破壊時の処理
            if(!e->isAlive())                   party[i]->lightCone->onKill(party[i], ctx);      // 敵撃破時の処理
            if(isCritOnAttack)                party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }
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
    if(isSamePath) 
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, e);
    }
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
        printf("[%s] 反撃スタックが0のため、反撃を行えませんでした。\n", name.c_str());
        return ;
    }

    buff.stack -= 1; // スタックを1減らす

    // EPの追加
    gainEP(5.0f);

    Damage d;
    printf("[%s] 反撃（スタック）\n", name.c_str());


    // 敵が攻撃可能でないとき
    if(!e->isTargetable())
    {
        // ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            e->status.MaxHp, e->status.CurrentHp,
            e->status.MaxToughness, e->status.Toughness,
            e->status.MaxEP, e->status.CurrentEP,
            e->status.MaxShield, e->status.Shield,
            this->name, e->name, static_cast<int>(dmg_total), false,
            "CtoE",
            "counter"
        );
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
    }
    // 敵が攻撃可能なとき
    else
    {   
        counterTrajectory = GiftTrajectoryTable() + UltSvargTrajectoryTable();  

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
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            e->status.MaxHp, math.sub(e->status.CurrentHp, static_cast<int>(dmg_total)),
            e->status.MaxToughness, e->status.Toughness,
            e->status.MaxEP, e->status.CurrentEP,
            e->status.MaxShield, e->status.Shield,
            this->name, e->name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "counter"
        );

        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, e);
        }

        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
        
        

        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        if(isSamePath)
        {
            lightCone->onInspectEnemyEnd(this, ctx, e);
            if(e->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, e);
            if(!e->isAlive()) lightCone->onWarmerKill(this, ctx); 
        }

        for(int i = 0; i < party.size(); i++)
        {
            if(party[i]->isSamePath)
            {
                if(e->isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);  // 靭性破壊時の処理
                if(!e->isAlive())                   party[i]->lightCone->onKill(party[i], ctx);      // 敵撃破時の処理
            }
        }
        //キャラの処理
        //弱点撃破していたらfirstToughnessをリセット
        if(e->isFirstToughnessBreak())
        {
            e->resetFirstToughness();
        }

  

        //隣接する敵へのダメージ処理1
        for(auto adjacentEnemy : adjacentEnemies)
        {   
            if(isSamePath) lightCone->onInspectEnemy(this, ctx, adjacentEnemy);
            
            float dmg_personal = 0.0f;
            isCritOnAttack = false;
            // 敵が攻撃可能でないとき
            if(!adjacentEnemy->isTargetable())
            {
                // ログに記録
                BattleLog::addDamage
                (
                    status.MaxHp, status.CurrentHp,
                    status.MaxToughness, status.Toughness,
                    status.MaxEP, status.CurrentEP,
                    status.MaxShield, status.Shield,
                    adjacentEnemy->status.MaxHp, adjacentEnemy->status.CurrentHp,
                    adjacentEnemy->status.MaxToughness, adjacentEnemy->status.Toughness,
                    adjacentEnemy->status.MaxEP, adjacentEnemy->status.CurrentEP,
                    adjacentEnemy->status.MaxShield, adjacentEnemy->status.Shield,
                    this->name, adjacentEnemy->name, static_cast<int>(dmg_personal), false,
                    "CtoE",
                    "counter"
                );
                //ダメージを与える
                adjacentEnemy->takeDamage(static_cast<int>(dmg_personal), this, "counter", ctx);
            }
            else
            {
                counterTrajectory = GiftTrajectoryTable() + UltSvargTrajectoryTable();  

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
                    d.DamageCalc_defMultiplier(adjacentEnemy->status.Level,
                    status.Level, adjacentEnemy->status.RealDef, 0.0f, status.def_Ignore),
                    d.AttributeRes_calc(adjacentEnemy->status.Physical_RES, status.Physical_RES_PEN),
                    d.DMGTaken_calc(adjacentEnemy->status.Physical_DMG_Taken, status.Follow_DMG_Taken),
                    d.DMG_Mitigation_Multiplier(adjacentEnemy->buffs),
                    d.BreakMulti_calc(adjacentEnemy->status.Toughness),
                    &adjacentEnemy->status
                );

                dmg_personal += dmg;
                // ログに記録
                BattleLog::addDamage
                (
                    status.MaxHp, status.CurrentHp,
                    status.MaxToughness, status.Toughness,
                    status.MaxEP, status.CurrentEP,
                    status.MaxShield, status.Shield,
                    adjacentEnemy->status.MaxHp, math.sub(adjacentEnemy->status.CurrentHp, static_cast<int>(dmg)),
                    adjacentEnemy->status.MaxToughness, adjacentEnemy->status.Toughness,
                    adjacentEnemy->status.MaxEP, adjacentEnemy->status.CurrentEP,
                    adjacentEnemy->status.MaxShield, adjacentEnemy->status.Shield,
                    this->name, adjacentEnemy->name, static_cast<int>(dmg), isCrit,
                    "CtoE",
                    "counter"
                );
                if(isSamePath && isCrit)
                {
                    lightCone->onWarmerCriticalHit(this, ctx, adjacentEnemy);
                }

            }

            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                adjacentEnemy->status.MaxHp, math.sub(adjacentEnemy->status.CurrentHp, static_cast<int>(dmg_personal)),
                adjacentEnemy->status.MaxToughness, adjacentEnemy->status.Toughness,
                adjacentEnemy->status.MaxEP, adjacentEnemy->status.CurrentEP,
                adjacentEnemy->status.MaxShield, adjacentEnemy->status.Shield,
                this->name, adjacentEnemy->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "counter"
            );
            
            //ダメージを与える
                adjacentEnemy->takeDamage(static_cast<int>(dmg_personal), this, "counter", ctx);

            //すべての敵に与えたダメージを合計する
            dmg_total += dmg_personal;

            //敵１体に対する処理
            //遺物の処理
            //光円錐の処理
            if(isSamePath)
            {
                lightCone->onInspectEnemyEnd(this, ctx, adjacentEnemy);
                if(adjacentEnemy->isToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, adjacentEnemy);
                if(!adjacentEnemy->isAlive()) lightCone->onWarmerKill(this, ctx);
            }

            for(int i = 0; i < party.size(); i++)
            {
                if(party[i]->isSamePath)
                {
                    if(adjacentEnemy->isToughnessBreak())   party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);  // 靭性破壊時の処理
                    if(!adjacentEnemy->isAlive())           party[i]->lightCone->onKill(party[i], ctx);      // 敵撃破時の処理
                }
            }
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
    if(isSamePath) 
    {
        lightCone->onAttackEnd(this, ctx, targetEnemies);
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(isCritOnAttack) party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, targetIndex);
        }
    }
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
}

Clara::~Clara()
{
    //何もしない
}




void Clara::useBasicAttack(Enemy& target, BattleContext& ctx, int select) 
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
    gainEP(10.0f);
    //通常攻撃の処理
    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());

    

    //敵が攻撃可能でないとき
    if(target.isTargetable() == false)
    {
        //ログに記録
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
    if(isSamePath) 
    {
        lightCone->onSkill(this, ctx, targetEnemies);
        lightCone->onAttack(this, ctx, targetEnemies);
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
    //スキルの処理
    Damage d;
    printf("[%s] スキル\n", name.c_str());

    for(auto e : enemies)
    {
        if(isSamePath) lightCone->onInspectEnemy(this, ctx, e);

        float dmg_personal = 0.0f;
        //敵が攻撃可能でないとき
        if(!e->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                e->status.MaxHp, math.sub(e->status.CurrentHp, static_cast<int>(dmg_personal)),
                e->status.MaxToughness, e->status.Toughness,
                e->status.MaxEP, e->status.CurrentEP,
                e->status.MaxShield, e->status.Shield,
                this->name, e->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "skill_total"
            );
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
            if(isSamePath) lightCone->onInspectEnemyEnd(this, ctx, e);
        }
        //敵が攻撃可能なとき
        else
        {
            skillTrajectry = SkillTrajectoryTable() * 0.25f;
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
                BattleLog::addDamage
                (
                    status.MaxHp, status.CurrentHp,
                    status.MaxToughness, status.Toughness,
                    status.MaxEP, status.CurrentEP,
                    status.MaxShield, status.Shield,
                    e->status.MaxHp, math.sub(e->status.CurrentHp, static_cast<int>(dmg)),
                    e->status.MaxToughness, e->status.Toughness,
                    e->status.MaxEP, e->status.CurrentEP,
                    e->status.MaxShield, e->status.Shield,
                    this->name, e->name, static_cast<int>(dmg), isCrit,
                    "CtoE",
                    "skill"
                );

                if(isSamePath && isCrit)
                {
                    lightCone->onWarmerCriticalHit(this, ctx, e);
                }
            }
            
            //MARKが付与されている場合、追加でダメージを与える
            if(BuffEntry* buff = searchBuff(DEBUFFID_CLARA_COUNTER_MARK, e); buff != nullptr)
            {  
                skillTrajectry = SkillSvargTrajectoryTable() * 0.25f;  
                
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
                    BattleLog::addDamage
                    (
                        status.MaxHp, status.CurrentHp,
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        e->status.MaxHp, math.sub(e->status.CurrentHp, static_cast<int>(dmg)),
                        e->status.MaxToughness, e->status.Toughness,
                        e->status.MaxEP, e->status.CurrentEP,
                        e->status.MaxShield, e->status.Shield,
                        this->name, e->name, static_cast<int>(dmg), isCrit,
                        "CtoE",
                        "skill"
                    );
                    if(isSamePath && isCrit)
                    {
                        lightCone->onWarmerCriticalHit(this, ctx, e);
                    }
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
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                e->status.MaxHp, math.sub(e->status.CurrentHp, static_cast<int>(dmg_personal)),
                e->status.MaxToughness, e->status.Toughness,
                e->status.MaxEP, e->status.CurrentEP,
                e->status.MaxShield, e->status.Shield,
                this->name, e->name, static_cast<int>(dmg_personal), false,
                "CtoE",
                "skill_total"
            );
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }

        //すべての敵に与えたダメージを合計する
        dmg_total += dmg_personal;
        
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        if(isSamePath)
        {
            lightCone->onInspectEnemyEnd(this, ctx, e);
            if(e->isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, e);
            if(!e->isAlive()) lightCone->onWarmerKill(this, ctx);
        }

        for(int i = 0; i < party.size(); i++)
        {
            if(party[i]->isSamePath)
            {
                if(e->isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies); // 靭性破壊時の処理
                if(!e->isAlive())                   party[i]->lightCone->onKill(party[i], ctx);      // 敵撃破時の処理
            }
        }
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
    if(isSamePath) 
    {
        lightCone->onSkillEnd(this, ctx, targetEnemies);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(isCritOnAttack) party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onSkillEnd(targetEnemies, ctx, select);
        }
    }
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
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    //遺物の処理
    
    //光円錐の処理
    if(isSamePath) lightCone->onUltimate(this, ctx, targetEnemies);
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
    if(isSamePath) lightCone->onUltimateEnd(this, ctx, targetEnemies);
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

void Clara::onMyTurnEnd(BattleContext& ctx)
{
}

void Clara::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) 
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
    name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
    //キャラの処理
    applyCounterAttackBuff(*ctx.getEnemyById(id, enemy_id));            // 反撃マークを付与する
    onTakeDamaged(*ctx.getEnemyById(id, enemy_id), ctx, 0);             // 反撃処理を行う
    //光円錐の処理
    //遺物の処理
}


