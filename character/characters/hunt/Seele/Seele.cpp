#include <cstdio>
#include <ctime>


#include "Seele.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleContext.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\ActionPoints.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"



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
    mDamageCalc.SetTable(&mTable);

    //固有ステート初期化
    canFollowUp         = false;
    previouszouhuku     = false;

}

void Seele::zouhukuBuff()
{
    BuffEntry buff;
    buff.sourceId = this->id;   // Seele固有のID
    buff.uniqueId = -1; // 固有IDは-1に設定
    buff.either   = BUFF;
    buff.buffId   = BUFFID_SEELE_ZOUHUKU;
    buff.type     = BUFF_DEBUFF_MAX;
    buff.isOwnBuff  = true;
    buff.isChar   = true;
    buff.isSkill   = true;
    buff.isDoT = false;
    buff.value    = 0.0f;
    buff.duration = mTable.getZouhukuBuffDuration();
    buff.stack    = -1;
    buff.durationType = DURATION_TYPE_TURN;

    // 同じ光円錐からの同じバフだけ上書き
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);
}

//天賦　増幅状態のゼーレの与ダメがUP　
void Seele::applyGiftDmgUpBuff()  
{  
    if(!isBuffIdActive(BUFFID_SEELE_ZOUHUKU)) return;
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
    buff.value    = mTable.getFollowUpTrajectoryMultiplier();
    buff.duration = -1;
    buff.stack    = 0;
    buff.durationType = DURATION_TYPE_TURN;
    // 同じ光円錐からの同じバフだけ上書き
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);

}

//戦闘スキルを使用したときにゼーレの速度25%ブースト　3ターン継続
void Seele::skillSpdBoost()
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
        buff.value    = mTable.getSkillSpdBoostValue();
        buff.duration = mTable.getSkillSpdBoostDuration();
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
void Seele::applyAdditional1()
{
    if (!status.AdditionalAbility1_isOn) return;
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
        buff.value      = mTable.getAdditional1BuffValue();
        buff.duration   = mTable.getAdditional1BuffDuration();
        buff.stack      = mTable.getAdditional1BuffStack();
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
            existingBuff->value = (mTable.getAdditional1BuffValue() * buff.stack);
        }
        applyBuffEffect(*existingBuff);
    } 
    else 
    {
        addBuff(buff);
    }

}
    
       

//昇格４ 
void Seele::applyAdditional2()
{
    if(isBuffIdActive(BUFFID_SEELE_ZOUHUKU) && status.AdditionalAbility2_isOn)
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
        buff.isDoT      = false;
        buff.value      = mTable.getAdditional2BuffValue();
        buff.duration   = -1;
        buff.stack      = -1;
        buff.durationType   = DURATION_TYPE_FOREVER;
        
        removeBuffByBuffId(buff.buffId);
        addBuff(buff);
    }

    
}

void Seele::applyAdditional3(BattleContext& ctx)
{
    if(!status.AdditionalAbility3_isOn) return;
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_plus_percent(ap.getSearchUnit(this), 0.20f);
}

Seele::~Seele()
{
    //何もしない
}



void Seele::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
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
    if(canFollowUp && !isAdditionalTurn) 
    {
        canFollowUp =false; //追加攻撃フラグリセット        
    }

    //EPの回復
    gainEP(mTable.getBasicAttackEP());

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getBasicAttackHitCount(); i++)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );

            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_QUANTUM, ctx);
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
    
    //敵を倒したときにバフを追加する処理
    if(!target.isAlive())
    {  
        applyAdditional1();
        //追加ターン
        if(!isAdditionalTurn) 
        {
            zouhukuBuff();//天賦
            applyGiftDmgUpBuff();
            applyAdditional2();//昇格４
            additionalTurn();
            return;
        }
    }
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

}



void Seele::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] スキル:\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    
    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    if(canFollowUp && !isAdditionalTurn) 
    {
        canFollowUp =false; //追加攻撃フラグリセット      
    }
    skillSpdBoost();
    
    //EPの追加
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
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;   
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }

        //靭性削り
        reductionToughness(target, mTable.getSkillReduction(), ELEMENT_QUANTUM, ctx);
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
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    if(!target.isAlive())
    {  
        applyAdditional1();
        //追加ターン
        if(!isAdditionalTurn)
        {
            zouhukuBuff();//天賦
            applyGiftDmgUpBuff();
            applyAdditional2();//昇格４
            additionalTurn();
            return;
        }
    }

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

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
    printf("[%s] スキル:追加攻撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    if(!canFollowUp) {printf("[useSkillByAttackZero] return"); return;}
    skillSpdBoost();
    //EPの追加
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
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            
            //ログに記録
            BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }

        //靭性削り
        reductionToughness(target, mTable.getSkillReduction(), ELEMENT_QUANTUM, ctx);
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
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    if(!target.isAlive())
    {
        applyAdditional1();
        zouhukuBuff();//天賦
        applyGiftDmgUpBuff();
        applyAdditional2();//昇格４
        additionalTurn();
        
    }
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}



void Seele::useSkillByAttackMin(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] スキル:追加攻撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    if(!canFollowUp) {printf("[useSkillByAttackMin] return"); return;}
    skillSpdBoost();
    //EPの追加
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

            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f, ctx);

            dmg_total += dmg;

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);

        }
        //靭性削り
        reductionToughness(target, mTable.getSkillReduction(), ELEMENT_QUANTUM, ctx);

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    checkTargetableForEnemies(targetEnemies, ctx);
    if(!target.isAlive())
    {
        applyAdditional1();
        zouhukuBuff();//天賦
        applyGiftDmgUpBuff();
        applyAdditional2();//昇格４

        additionalTurn();

    }
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
} 



void Seele::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 奥義：乱れ蝶\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimatelightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);
    //-----確定で増幅状態になる------

    zouhukuBuff();//天賦
    applyGiftDmgUpBuff();
    applyAdditional2();//昇格４
    //-----------------------------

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
        //ダメージ計算
        dmg = mDamageCalc.Damage(this, &target, Ultimate, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;
        
        //靭性削り
        reductionToughness(target, mTable.getUltReduction(), ELEMENT_QUANTUM, ctx);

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
    if(!target.isAlive())
    {
        applyAdditional1();
        additionalTurn();
    }

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
    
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
    if(!isBuffIdActive(BUFFID_SEELE_ZOUHUKU) && (isBuffIdActive(BUFFID_SEELE_GIFT_DMG_ALL_UP) || isBuffIdActive(BUFFID_SEELE_ADDITIONAL2)))
    {
        removeBuffByBuffId(BUFFID_SEELE_GIFT_DMG_ALL_UP);
        removeBuffByBuffId(BUFFID_SEELE_ADDITIONAL2);
    }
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

void Seele::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Seele::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Seele::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    applyAdditional3(ctx);
}

void Seele::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void Seele::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Seele::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Seele::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Seele::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}

//CharacterクラスのtakeDamageをオーバーライドする
void Seele::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Seele::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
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
