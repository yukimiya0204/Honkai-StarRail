#include <cstdio>
#include <ctime>
#include <random>

#include "Himeko.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"


Himeko::Himeko()
{
    //Character基底クラスのメンバを設定
    status.name = "Himeko";
    id   = JsonLoader::nameToId(status.name);
    element = ELEMENT_FIRE;
    path = PATH_ERUDITION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);
    loadPrameters();

    //固有ステート初期化
    trailblazingCharges = 0;
    canFollowUp         = false;
}

void Himeko::loadPrameters()
{
    basicAttackEP = mTable.getBasicAttackEP();
    basicAttackHitCount = mTable.getBasicAttackHitCount();
    basicAttackReduction = mTable.getBasicAttackReduction();
    skillEP = mTable.getSkillEP();
    SkillHitCount_Main = mTable.getSkillHitCount_Main();
    SkillHitCount_Adj = mTable.getSkillHitCount_Adj();
    skillReduction_Main = mTable.getSkillReduction_Main();
    skillReduction_Adj = mTable.getSkillReduction_Adj();
    ultEP = mTable.getUltEP();
    ultReduction = mTable.getUltReduction();
    followUpMaxStack = mTable.getFollowUpMaxStack();
    followUpEP = mTable.getFollowUpEP();
    followHitCount = mTable.getFollowHitCount();
    followUpReduction = mTable.getFollowUpReduction();
    additional1BaseRate = mTable.getAdditional1BaseRate();
    additional1DebuffDuration = mTable.getAdditional1DebuffDuration();
    additional1DebuffValue = mTable.getAdditional1DebuffValue();
    additional3BoostValue = mTable.getAdditional3BoostValue();
    additional2DmgBoost = mTable.getAdditional2DmgBoost();
    additional3HpAboveRate = mTable.getAdditional3HpAboveRate();
}


//追加能力２    
bool Himeko::hasBurnOrHimekoDebuff(const Enemy& target) const 
{
    for(const auto& buff : target.buffs)
    {
        if(buff.type == DEBUFF_BURN ||
           buff.buffId == DEBUFFID_HIMEKO_ADDITIONAL1)
        {
            return true;
        }
    }
    return false;
}

//-------------------------------------------------
//追加能力１，２，３  trueの時だけ　コンストラクタで設定する
//-----------------------------------------------
//追加能力１
void Himeko::HimekoAdditional1(Enemy& target)
{
    if(!status.AdditionalAbility1_isOn) return;
    float realchance = mDamageCalc.DebuffHitRate_calc(0.50f, status.EffectHit, target.status.EffectRes, target.status.BurnRes);
    // 乱数生成の初期化
    float roll = RandomGen::getRandomFloat();
    if(roll <= realchance)
    {
        printf("[%s] skillDbuff\n", status.name.c_str());
        BuffEntry buff;
            buff.sourceId = this->id;   // Himeko固有のID
            buff.uniqueId = -1; 
            buff.either   = DEBUFF;
            buff.buffId   = DEBUFFID_HIMEKO_ADDITIONAL1;
            buff.type     = BUFF_DEBUFF_MAX;
            buff.isOwnBuff  = false;
            buff.isChar     = true;
            buff.isSkill   = true;
            buff.isDoT = true;
            buff.value    = additional1DebuffValue;
            buff.duration = additional1DebuffDuration;
            buff.stack   = 0;
            buff.durationType = DURATION_TYPE_TURN;
        
        target.removeBuffByBuffId(buff.buffId);
        target.addBuff(buff);
    }
}


//追加能力３

void Himeko::applyAdditional3Boost()
{
    printf("[昇格６適用前%s 会心率] : %.2f\n", status.name.c_str(), status.CritRate);
    if(!status.AdditionalAbility3_isOn || !isHpAbove())
        return;
    for(size_t i = 0; i < this->buffs.size(); i++)
    {
        if(buffs[i].buffId == BUFFID_HIMEKO_ADDITIONAL3)
        {
            removeBuffByBuffId(BUFFID_HIMEKO_ADDITIONAL3);
        }
    }

    BuffEntry buff;
        buff.sourceId = this->id;   // Himeko固有のID
        buff.uniqueId = -1;
        buff.either     = BUFF;
        buff.buffId     = BUFFID_HIMEKO_ADDITIONAL3;
        buff.type       = BUFF_CRIT_RATE_UP;
        buff.isOwnBuff  = true;
        buff.isChar      = true;
        buff.isSkill    = true;
        buff.isDoT = false;
        buff.value      = additional3BoostValue;
        buff.duration   = -1;
        buff.stack      = 0;
        buff.durationType = DURATION_TYPE_FOREVER;
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);

    printf("[昇格６適用後%s 会心率] : %.2f\n", status.name.c_str(), status.CritRate);
    return ;
}


bool Himeko::isHpAbove() const 
{
    if(status.MaxHp <= 0) return false;
    float hpRate = (float)status.CurrentHp / (float)status.MaxHp;
    return hpRate >= additional3HpAboveRate;
}

void Himeko::triggerFollowUp(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    float TriggerFollowTrajectry = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.insert(targetEnemies.begin(), &target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    lightcone->onFirstFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstFollowUpAttackCharacter(targetEnemies, ctx, select);
    applyAdditional3Boost();
    //EPの追加
    gainEP(followUpEP);

    printf("[%s] 追撃発動！\n", status.name.c_str());
    for(auto& enemy : targetEnemies)
    {
        dmg_personal = 0.0f;
        lightcone->onFirstInspectEnemylightcone(ctx, enemy, id);
        if(!target.isTargetable())
        {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "followup_total", ctx);
        }
        else
        {
            for(int i = 0; i < followHitCount; i++)
            {
                // 乱数生成の初期化
                isCrit = isCritical();
                //ダメージ計算
                dmg = mDamageCalc.Damage(this, &target, FollowUp, i, isCrit, 0.0f, 0.0f, ctx);
                dmg_total += dmg;

                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "follow-up" );
                lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
            }

            //靭性削り
            reductionToughness(target, followUpReduction, ELEMENT_FIRE, ctx);

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
            //ダメージを与える
            target.takeDamage(static_cast<int>(dmg_total), this, "followup_total", ctx);
        }
        lightcone->onLastInspectEnemylightcone(ctx, enemy, id);
    }
    //遺物の処理
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    lightcone->onLastFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastFollowUpAttackCharacter(targetEnemies, ctx, select);
    applyAdditional3Boost();
    HimekoAdditional1(target);
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //フラグをリセット
    canFollowUp = false;

    resetEnemyFirstToughness(ctx);

}

Himeko::~Himeko()
{
    //何もしない
}


//---------------------------------------------------------
//通常攻撃、スキル、ウルト、天賦詳細
//---------------------------------------------------------

void Himeko::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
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
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    //EPの追加
    gainEP(basicAttackEP);

    //敵が攻撃可能でないとき
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < basicAttackHitCount; i++)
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
        reductionToughness(target, basicAttackReduction, ELEMENT_FIRE, ctx);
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
    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    HimekoAdditional1(target);   
    //敵が弱点撃破されていたら炎核スタックを積む
    if(target.isFirstToughnessBreak())
    {
        trailblazingCharges++;
        printf("[%s] 炎核スタック: %d / 3\n", 
            status.name.c_str(), trailblazingCharges);
        //スタックが3になったら追撃フラグを立てる
        if(trailblazingCharges >= 3)
        {
            canFollowUp         = true;
            trailblazingCharges = 0;
        }
    }
    onLastBasicCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, ctx, select);
    }

}

void Himeko::useSkill(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] スキル:灼熱の波動\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    std::vector<Enemy*>& targets = ctx.getAdjacentTargets(&target, select);
    BattleSimulator& sim = ctx.getBattleSimulator();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float skillTrajectory = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    for(Enemy* e : targets)
    {
        targetEnemies.push_back(e);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    applyAdditional3Boost();

    //EPの追加
    gainEP(skillEP);

    if(!target.isTargetable())
    {
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);
    }
    else
    {

        for(int i = 0; i < SkillHitCount_Main; i++)
        { 
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f, ctx);
            //ダメージを合計
            dmg_total += dmg;   

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }

        //靭性削り
        reductionToughness(target, skillReduction_Main, ELEMENT_FIRE, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total", ctx);

        //キャラの処理
        
    }

    //キャラの処理
    applyAdditional3Boost();
    HimekoAdditional1(target);
    //敵が弱点撃破されていたら炎核スタックを積む
    if(target.isFirstToughnessBreak())
    {
        trailblazingCharges++;
        printf("[%s] 炎核スタック: %d / 3\n", 
            status.name.c_str(), trailblazingCharges);
        //スタックが3になったら追撃フラグを立てる
        if(trailblazingCharges >= 3)
        {
            canFollowUp         = true;
            trailblazingCharges = 0;
        }
    }
    
    //遺物の処理
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    resetEnemyFirstToughness(ctx);

    //隣接する敵
    for(auto t : targets)
    {
        lightcone->onFirstInspectEnemylightcone(ctx, t, id);
        float dmg_personal = 0.0f;

        if(!t->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }
        else
        {
            for(int i = 0; i < SkillHitCount_Adj; i++)
            {
                // 乱数生成の初期化
                isCrit = isCritical();

                //ダメージ計算
                dmg = mDamageCalc.Damage(this, t, Skill_Adjacent, i, isCrit, 0.0f, 0.0f, ctx);
                //ダメージを合計
                dmg_personal += dmg;
                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg), "CtoE", "skill" );

                lightcone->onCriticalHitlightcone(ctx, t, isCrit, id);
                
            }

            //靭性削り
            reductionToughness(*t, skillReduction_Adj, ELEMENT_FIRE, ctx);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total", ctx);
        }

        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightcone->onLastInspectEnemylightcone(ctx, t, id);
        //キャラの処理
        HimekoAdditional1(*t);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    applyAdditional3Boost();
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    resetEnemyFirstToughness(ctx);
    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, ctx, select);
    }

}

void Himeko::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    // 他のキャラクターにスキルを使用する場合の処理（ないので空でOK）  
}

void Himeko::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s] 奥義：終末の業火\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;

    for(auto& e : enemies)
    {
        targetEnemies.push_back(e);
    }

   
    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimatelightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, ctx, select);
    applyAdditional3Boost();

    //EPの追加と消費
    consumeEP();
    gainEP(ultEP);
   
    for(auto& e : enemies)
    {
        lightcone->onFirstInspectEnemylightcone(ctx, e, id);
        float dmg_personal = 0.0f;
        //敵が攻撃可能でないとき
        if(!e->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
        else
        {
            // 乱数生成の初期化
            isCrit = isCritical();

            //ダメージ計算
            dmg = mDamageCalc.Damage(this, e, Ultimate, -1, isCrit, 0.0f, 0.0f, ctx);
            //ダメージを合計
            dmg_personal += dmg;

            //靭性削り
            reductionToughness(*e, ultReduction, ELEMENT_FIRE, ctx);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            lightcone->onCriticalHitlightcone(ctx, e, isCrit, id);
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "ult_total", ctx);
        }
        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightcone->onLastInspectEnemylightcone(ctx, e, id);
        //キャラの処理
        HimekoAdditional1(*e);
    }


    
    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimatelightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastUltimateCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //奥義でも炎核スタックを積む
    trailblazingCharges++;
    if(trailblazingCharges >= 3)
    {
        canFollowUp = true;
        trailblazingCharges = 0;
    }
    applyAdditional3Boost();

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, ctx, select);
    }

}

void Himeko::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
    // 他のキャラクターに必殺技を使用する場合の処理（ないので空でOK）  
}

void Himeko::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
}
void Himeko::onAlive(BattleContext& ctx)
{

}
void Himeko::onDead(BattleContext& ctx)
{
    
}

void Himeko::onTurnStart(BattleContext& ctx) {
    // ターン開始時の処理（なければ空でOK）
}
void Himeko::onMyTurnStart(BattleContext& ctx) {
}
void Himeko::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) {
}
void Himeko::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) {
    // ターン終了時の処理（なければ空でOK）
}
void Himeko::onInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Himeko::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
    if(hasBurnOrHimekoDebuff(target))
    {
        status.Skill_DMG_Boost += additional2DmgBoost; 
    }
}

void Himeko::onInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Himeko::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
    if(hasBurnOrHimekoDebuff(target))
    {
        status.Skill_DMG_Boost -= additional2DmgBoost; 
    }
}

void Himeko::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    
}

void Himeko::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    
}

void Himeko::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Himeko::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Himeko::onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Himeko::onTakeDamaged(Enemy& target, BattleContext& ctx, int select) {
    // ダメージを受けた時の処理（なければ空でOK）
}

void Himeko::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Himeko::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    applyBuffsByDamageTaken(*this, ctx);
    applyAdditional3Boost();//姫子の追加3
    Status_ClampHp(&status);

    if(!isAlive())
    {
        onDead(ctx);
        applyBuffsByDeath(*this, ctx);
    }

    printf("[%s] %dダメージ -> %d/%d\n",
    status.name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
}
