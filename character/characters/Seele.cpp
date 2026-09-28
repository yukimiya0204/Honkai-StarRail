#include <cstdio>
#include <ctime>


#include "Seele.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"




Seele::Seele()
{
    //Character基底クラスのメンバを設定
    
    name = "Seele";
    id   = JsonLoader::nameToId(name);
    printf("[Seele コンストラクタ]id : %d\n", id);
    element = ELEMENT_QUANTUM;
    path = PATH_THEHUNT;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //固有ステート初期化
     
        canFollowUp         = false;
        zouhuku             = false;
        previouszouhuku     = false;

    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    //実験用の軌跡レベル（鍋のゼーレ）
    BasicTrajectory = 4; //1~ 7
    SkillTrajectory = 6;//1~ 12
    UltTrajectory = 6;//1~ 12
    GiftTrajectory = 6;//1~ 12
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
// 通常攻撃 (Lv.1〜Lv.7)
float Seele::BasicTrajectoryTable() const 
{
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

// 戦闘スキル (Lv.1〜Lv.12)
float Seele::SkillTrajectoryTable() const 

{
    const float table[] = 
    { 
        1.80f, 1.98f, 2.16f, 2.34f, 2.52f, 2.70f, 
        2.925f, 3.15f, 3.375f, 3.60f, 3.78f, 3.96f 
    };
    return table[SkillTrajectory - 1];
}

// 必殺技 (Lv.1〜Lv.12)
float Seele::UltTrajectoryTable() const 
{
    const float table[] = 
    { 
        3.60f, 3.96f, 4.32f, 4.68f, 5.04f, 5.40f, 
        5.85f, 6.30f, 6.75f, 7.20f, 7.56f, 7.92f 
    };
    return table[UltTrajectory - 1];
}

// 天賦 (Lv.1〜Lv.12)
float Seele::GiftTrajectoryTable() const 
{
    // 40%, 44%, 48%, 52%, 56%, 60%, 65%, 70%, 75%, 80%, 84%, 88%
    const float table[] = 
    { 
        0.40f, 0.44f, 0.48f, 0.52f, 0.56f, 0.60f,
        0.65f, 0.70f, 0.75f, 0.80f, 0.84f, 0.88f 
    };
    return table[GiftTrajectory - 1];
}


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
        buff.value    = GiftTrajectoryTable();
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
    if(isSamePath)
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onBasicAttack(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, &target);
    }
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

    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());

    
    if(!target.isTargetable())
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
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "basic_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.30f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.70f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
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

            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg)),
                target.status.MaxToughness, target.status.Toughness,
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "basic"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_QUANTUM, id);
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
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "basic_total"
        );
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
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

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
    if(isSamePath) 
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onSkill(this, ctx, targetEnemies);
        lightCone->onAttack(this, ctx, targetEnemies);
    }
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

    Damage d;
    printf("[%s] スキル:\n", name.c_str());
    

    if(!target.isTargetable())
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
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillkHitCount; i++)
        {
            switch(i)
            {
                case 0: {skillTrajectry = SkillTrajectoryTable() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry= SkillTrajectoryTable() * 0.60f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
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
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg)),
                target.status.MaxToughness, target.status.Toughness,
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "skill"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_QUANTUM, id);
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
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }

    //遺物の処理
    
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onSkillEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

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
        if(isSamePath)
        {
            lightCone->onKill(this, ctx);  
        }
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
    if(isSamePath) 
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onSkill(this, ctx, targetEnemies);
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
    if(!canFollowUp) {printf("[useSkillByAttackZero] return"); return;}
    addSpeedBoostBySkill();
    //EPの追加
    gainEP(30.0f);

    Damage d;
    printf("[%s] スキル:追加攻撃\n", name.c_str());


    if(!target.isTargetable())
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
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillkHitCount; i++)
        {
            switch(i)
            {
                case 0: {skillTrajectry = SkillTrajectoryTable() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry1%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry2%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry= SkillTrajectoryTable() * 0.60f;  printf("skillTrajectry3%.3f\n", skillTrajectry); break;}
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
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg)), 
                target.status.MaxToughness, target.status.Toughness, 
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "skill"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
            
        }

        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_QUANTUM, id);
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
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "skill_total"
        );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }

    //遺物の処理    

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onSkillEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())               party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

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
    if(isSamePath) 
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onSkill(this, ctx, targetEnemies);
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
    if(!canFollowUp) {printf("[useSkillByAttackMin] return"); return;}
    addSpeedBoostBySkill();
    //EPの追加
    gainEP(30.0f);
    
    Damage d;
    printf("[%s] スキル:追加攻撃\n", name.c_str());


    if(!target.isTargetable())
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
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {
        for(int i = 0; i < SkillkHitCount; i++)
        {
            switch(i){
                case 0: {skillTrajectry = SkillTrajectoryTable() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry= SkillTrajectoryTable() * 0.60f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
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
            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg)),
                target.status.MaxToughness, target.status.Toughness,
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "skill"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }

        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 20.0f, ELEMENT_QUANTUM, id);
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
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "skill_total"
        );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onSkillEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);

           
        }
    }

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
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float ultTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    //遺物の処理
    //光円錐の処理
    if(isSamePath) 
    {
        lightCone->onInspectEnemy(this, ctx, &target);
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onUltimate(this, ctx, targetEnemies);
    }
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

    Damage d;
    printf("[%s] 奥義：乱れ蝶\n", name.c_str());


    if(!target.isTargetable())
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
            "ult_total"
        );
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
            d.BaseDmg_calc(status.RealAtk, UltTrajectoryTable(), 0),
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
            "ult_total"
        );
        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, &target);
        }

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "ult_total", ctx);
    }
    //遺物の処理    

    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onUltimateEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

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

void Seele::onMyTurnEnd(BattleContext& ctx)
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
    name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
    //キャラの処理
    //光円錐の処理
    //遺物の処理
}

