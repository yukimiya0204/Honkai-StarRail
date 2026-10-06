#include <cstdio>
#include <ctime>


#include "Seele.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"




Seele::Seele()
{
    //Character基底クラスのメンバを設定
    
    status.name = "Seele";
    id   = JsonLoader::nameToId(status.name);
    printf("[Seele コンストラクタ]id : %d\n", id);
    element = ELEMENT_QUANTUM;
    path = PATH_THEHUNT;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);

    //固有ステート初期化
     
        canFollowUp         = false;
        zouhuku             = false;
        previouszouhuku     = false;

    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    //実験用の軌跡レベル（鍋のゼーレ）
    canFollowUp = false;//bool型

    BasicAttackHitCount = 2;
    SkillkHitCount      = 4;
    UltHitCount         = 1;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false
}


//----------------------------------------------------------
//ダメージ倍率テーブル
//---------------------------------------------------------
//天賦　増幅状態のゼーレの与ダメがUP　軌跡レベルで変わる
void Seele::isGiftTrajectory()  
{
    if(zouhuku)
    {   
        BuffEntry buff;
        buff.sourceId = this->id;   // Seele固有のID
        buff.uniqueId = -1; // 固有IDは-1に設定
        buff.either   = BUFF;
        buff.buffId   = BUFFID_SEELE_GIFT_DMG_ALL_UP;
        buff.type     = BUFF_ALL_ELEMENT_DMG_UP;
        buff.isOwnBuff  = true;
        buff.isChar   = true;
        buff.isSkill   = true;
        buff.isDoT = false;
        buff.value    = mTable.Seele_GiftTrajectoryTable.Get();
        buff.duration = 3;
        buff.stack    = 0;
        buff.durationType = DURATION_TYPE_TURN;
        // 同じ光円錐からの同じバフだけ上書き
        removeBuffByBuffId(buff.buffId);
        addBuff(buff);
    }
    
}

//戦闘スキルを使用したときにゼーレの速度25%ブースト　3ターン継続
void Seele::addSpeedBoostBySkill()
{
    BuffEntry buff;
        buff.sourceId = this->id;   // Seele固有ID
        buff.uniqueId = -1; // 固有IDは-1に設定
        buff.either   = BUFF;
        buff.buffId   = BUFFID_SEELE_SKILL_SPD_BOOST;
        buff.type     = BUFF_SPD_UP;
        buff.isOwnBuff  = true;
        buff.isChar   = true;
        buff.isSkill   = true;
        buff.isDoT = false;
        buff.value    = 0.25f;
        buff.duration = 3;
        buff.stack    = 0;  
        buff.durationType = DURATION_TYPE_TURN;

        // 同じ光円錐からの同じバフだけ上書き
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);       
}

//追加ターンを呼ぶ 
void Seele::additionalTurn()
{
    if(!oneMore)
    {
        oneMore = true;
        remainingExtraTurn++;
        printf("onemore false\n");  
        printf("[additionalTurn]現在のremainingExtraTurnのスタック%d\n", remainingExtraTurn);
    }
    else
    {
        remainingExtraTurn++;
        printf("[additionalTurn]現在のremainingExtraTurnのスタック%d\n", remainingExtraTurn);
    }
}





//昇格２  ========完成=========
void Seele::WhenKillEnemyBuff()
{
    if (!AdditionalAbility1_isOn) return;
    BuffEntry buff;
        buff.sourceId   = this->id;
        buff.uniqueId   = -1; // 固有IDは-1に設定
        buff.either     = BUFF;
        buff.buffId     = BUFFID_SEELE_ADDITIONAL1;
        buff.type       = BUFF_ALL_ELEMENT_DMG_UP;
        buff.isOwnBuff  = true;
        buff.isChar     = true;
        buff.isSkill    = true;
        buff.isDoT = false;
        buff.value      = 0.50f;
        buff.duration   = 3;
        buff.stack = 3;
        buff.durationType = DURATION_TYPE_TURN;
    
    printf("complete preparation\n");

    // 1. バフが既に存在するかを判定する
    BuffEntry* existingBuff = nullptr;
    for (auto& b : buffs) 
    {
        if (b.buffId == buff.buffId) 
        {
            existingBuff = &b;
            break; // 見つかったのでループを抜ける
        }
    }
    
    if(existingBuff != nullptr)
    {
        removeBuffEffect(*existingBuff);
        // 値を更新
        existingBuff->value += buff.value;
        existingBuff->duration = buff.duration;
        if (existingBuff->value > (buff.value * buff.stack)) 
        { // 元のbuff.valueは0.50fなので注意
            existingBuff->value = (0.50f * buff.stack);
        }
        applyBuffEffect(*existingBuff);
    } 
    else 
    {
        addBuff(buff);
    }

}
    
       

//昇格４ 
void Seele::isZouhukuBuff()
{
    if(zouhuku)
    {
        BuffEntry buff;
        buff.sourceId   = this->id;
        buff.uniqueId   = -1; // 固有IDは-1に設定
        buff.either     = BUFF;
        buff.buffId     = BUFFID_SEELE_ADDITIONAL2;
        buff.type       = BUFF_QUANTUM_RES;
        buff.isOwnBuff  = true;
        buff.isChar     = true;
        buff.isSkill    = true;
        buff.isDoT = false;
        buff.value      = 0.25f;
        buff.duration   = 3;
        buff.stack      = 0;
        buff.durationType   = DURATION_TYPE_TURN;
        
        removeBuffByBuffId(buff.buffId);
        addBuff(buff);
    }

    
}

Seele::~Seele()
{
    //何もしない
}



void Seele::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] 通常攻撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float basicTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    
    //光円錐の処理
    lightCone->onFirstBasicLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onBasicAttackStart(targetEnemies, ctx, select);
        }
    }
    if(canFollowUp && !isAdditionalTurn) 
    {
        canFollowUp =false; //追加攻撃フラグリセット
        printf("canFollowUp を false にしました。\n");        
    }

    //EPの回復
    gainEP(20.0f);

    
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = mTable.Seele_BasicTrajectoryTable.Get() * 0.30f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = mTable.Seele_BasicTrajectoryTable.Get() * 0.70f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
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
                d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Basic_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;

            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );

            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_QUANTUM, id);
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

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onBasicAttackEnd(targetEnemies, ctx, select);
        }
    }
    
    //敵を倒したときにバフを追加する処理
    if(!target.isAlive())
    {  
        WhenKillEnemyBuff();
        //追加ターン
        if(!isAdditionalTurn) 
        {
            zouhuku = true;
            printf("Flag Up [additionalTurnFlag]\n");
            isZouhukuBuff();//昇格４
            isGiftTrajectory();//天賦
            additionalTurn();
            zouhuku = false;
            return;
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



void Seele::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] スキル:\n", status.name.c_str());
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
    lightCone->onFirstSkillLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onSkillStart(targetEnemies, ctx, select);
        }
    }
    if(canFollowUp && !isAdditionalTurn) 
    {
        canFollowUp =false; //追加攻撃フラグリセット      
    }
    addSpeedBoostBySkill();
    
    //EPの追加
    gainEP(30.0f);
    

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillkHitCount; i++)
        {
            switch(i)
            {
                case 0: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry= mTable.Seele_SkillTrajectoryTable.Get() * 0.60f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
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
                d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level,  target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );
            dmg_total += dmg;   
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_QUANTUM, id);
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
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onSkillEnd(targetEnemies, ctx, select);
        }
    }
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    if(!target.isAlive())
    {  
        WhenKillEnemyBuff();
        //追加ターン
        if(!isAdditionalTurn)
        {
            zouhuku = true;
            isZouhukuBuff();//昇格４
            isGiftTrajectory();//天賦
            additionalTurn();
            zouhuku = false;
            return;
        }
    }

    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }   

}


void Seele::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    // 他のキャラクターにスキルを使用する場合の処理（ないので空でOK）   
}



void Seele::useSkillByAttack(std::vector<Enemy*>& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    
    // ===== ガード =====
    if(target.empty() && enemies.empty())
    {
        printf("[Seele useSkillByAttack] 対象なし\n");
        return;
    }

    // ===== target 内の生存確認 =====
    std::vector<Enemy*> aliveTargets;
    for(Enemy* e : target)
    {
        if(e && e->isAlive()) aliveTargets.push_back(e);
    }

    // target が全滅 → enemies 全体から最小HPの生存敵を探す
    if(aliveTargets.empty())
    {
        printf("[Seele useSkillByAttack] target全滅 → 代替を探す\n");

        Enemy* subTarget = nullptr;
        int minSubHp = INT_MAX;

        for(Enemy* e : enemies){
            if(!e || !e->isAlive()) continue;

            // target に含まれていない敵を対象にする
            bool inTarget = false;
            for(Enemy* t : target)
            {
                if(e == t){ inTarget = true; break; }
            }

            if(!inTarget && e->status.CurrentHp < minSubHp)
            {
                minSubHp  = e->status.CurrentHp;
                subTarget = e;
            }
        }

        if(subTarget)
        {
            printf("[Seele] 代替追撃対象: %s HP=%d\n",
                subTarget->name.c_str(), subTarget->status.CurrentHp);
            useSkillByAttackZero(*subTarget, ctx, select);
        } 
        else 
        {
            // enemies 全体も全滅
            printf("[Seele] 全敵が倒れているため追撃なし\n");
        }

    } 
    else 
    {
        // target に生存している敵がいる → 最小HP の敵を攻撃
        Enemy* minEnemy = aliveTargets[0];
        int minHp = aliveTargets[0]->status.CurrentHp;

        for(int i = 1; i < (int)aliveTargets.size(); i++)
        {
            if(aliveTargets[i]->status.CurrentHp < minHp)
            {
                minHp    = aliveTargets[i]->status.CurrentHp;
                minEnemy = aliveTargets[i];
            }
        }

        printf("[Seele] 追撃対象（最小HP）: %s HP=%d\n",
            minEnemy->name.c_str(), minEnemy->status.CurrentHp);
        useSkillByAttackMin(*minEnemy, ctx, select);
    }

}

void Seele::useSkillByAttackZero(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] スキル:追加攻撃\n", status.name.c_str());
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
    if(!canFollowUp) {printf("[useSkillByAttackZero] return"); return;}
    addSpeedBoostBySkill();
    //EPの追加
    gainEP(30.0f);


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillkHitCount; i++)
        {
            switch(i)
            {
                case 0: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.10f;  printf("skillTrajectry1%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.10f;  printf("skillTrajectry2%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry= mTable.Seele_SkillTrajectoryTable.Get() * 0.60f;  printf("skillTrajectry3%.3f\n", skillTrajectry); break;}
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
                d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level,  target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;
            
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_QUANTUM, id);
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
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    if(!target.isAlive())
    {
        zouhuku = true;

        WhenKillEnemyBuff();
        isGiftTrajectory();//天賦
        isZouhukuBuff();//昇格４
        additionalTurn();
        
        printf("[debug] : useSkillByAttackZero remainingExtraTurn = %d\n", remainingExtraTurn);
        zouhuku = false;
    }
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
}



void Seele::useSkillByAttackMin(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] スキル:追加攻撃\n", status.name.c_str());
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
    if(!canFollowUp) {printf("[useSkillByAttackMin] return"); return;}
    addSpeedBoostBySkill();
    //EPの追加
    gainEP(30.0f);
    

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillkHitCount; i++)
        {
            switch(i){
                case 0: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = mTable.Seele_SkillTrajectoryTable.Get() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry= mTable.Seele_SkillTrajectoryTable.Get() * 0.60f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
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
                d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level,  target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightCone->onCriticalHitLightCone(ctx, &target, isCrit);

        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_QUANTUM, id);
        }

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    lightCone->onLastSkillLightCone(ctx, targetEnemies, select);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onSkillEnd(targetEnemies, ctx, select);
        }
    }
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    if(!target.isAlive())
    {
        zouhuku = true;

        WhenKillEnemyBuff();
        isGiftTrajectory();//天賦
        isZouhukuBuff();//昇格４

        additionalTurn();

        printf("[debug] : useSkillByAttackZero remainingExtraTurn = %d\n", remainingExtraTurn);
        zouhuku = false;
    }
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
} 



void Seele::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    Damage d;
    printf("[%s] 奥義：乱れ蝶\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    //遺物の処理
    //光円錐の処理
    lightCone->onFirstUltimateLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onUltimateStart(targetEnemies, ctx, select);
        }
    }
    //-----確定で増幅状態になる------
    zouhuku = true;
    isGiftTrajectory();
    isZouhukuBuff();//昇格４
    zouhuku = false;
    //-----------------------------

    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);

    


    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "ult_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    else
    {

        //乱数生成の初期化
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
            d.BaseDmg_calc(status.RealAtk, mTable.Seele_UltTrajectoryTable.Get(), 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
            d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );

        dmg_total += dmg;
        
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 30.0f, ELEMENT_QUANTUM, id);
        }

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "ult_total" );
        lightCone->onCriticalHitLightCone(ctx, &target, isCrit);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    //遺物の処理    

    //光円錐の処理
    lightCone->onLastUltimateLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onUltimateEnd(targetEnemies, ctx, select);
        }
    }
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    if(!target.isAlive())
    {
        WhenKillEnemyBuff();
        additionalTurn();
    }

    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
    
}

void Seele::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{   
    // 他のキャラクターに必殺技を使用する場合の処理（ないので空でOK）  
}

void Seele::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
}

void Seele::onAlive(BattleContext& ctx)
{
}

void Seele::onDead(BattleContext& ctx)
{
}
void Seele::onTurnStart(BattleContext& ctx)
{
}



void Seele::onMyTurnStart(BattleContext& ctx)
{
}

void Seele::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

//ターン終了時にHPが50%未満の敵がいる場合、追加攻撃の準備をする
void Seele::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    //デバック
    if(targets.empty())         printf("empty\n");
    for(auto& target: targets)  printf("[auto debug]\n");
        
    //デバックここまで

    if(!canFollowUp)
    {
        for(auto& target: targets)
        {
            printf("[onTurnEnd] %d, %d\n", target->status.CurrentHp, target->status.MaxHp);
            if(target->status.CurrentHp < (target->status.MaxHp * 0.50f))
            {
                printf("[Seele onTurnEnd] canFollowUp が立った\n");
                canFollowUp = true;
                useSkillByAttack(targets, ctx, select);
                break;
            }
        }
    }
    else
    {
        printf("[Seele onTurnEnd] canFollowUP 使攻撃なし\n");
    }
}

void Seele::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Seele::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Seele::onHealStart(Character& target, BattleContext& ctx)
{
}

void Seele::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Seele::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Seele::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Seele::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Seele::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Seele::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

//CharacterクラスのtakeDamageをオーバーライドする
void Seele::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Seele::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    //遺物の処理
    //光円錐の処理
    //キャラの処理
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
    //キャラの処理
    //光円錐の処理
    //遺物の処理
}
