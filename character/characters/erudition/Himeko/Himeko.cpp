#include <cstdio>
#include <random>

#include "Himeko.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\lightcone\Lightcone.h"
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

    //固有ステート初期化
    trailblazingCharges = 0;
    canFollowUp         = false;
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
    if(!status.additionalAbility1_isOn) return;
    float realchance = mDamageCalc.DebuffHitRate_calc(0.50f, status.EffectHit, target.status.effectRes, target.status.burn_RES);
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
            buff.value    = mTable.getAdditional1DebuffValue();
            buff.duration = mTable.getAdditional1DebuffDuration();
            buff.stack   = 0;
            buff.durationType = DURATION_TYPE_TURN;
        
        target.removeBuffByBuffId(buff.buffId);
        target.addBuff(buff);
    }
}


//追加能力３

void Himeko::applyAdditional3Boost()
{
    printf("[昇格６適用前%s 会心率] : %.2f\n", status.name.c_str(), status.critRate);
    if(!status.additionalAbility3_isOn || !isHpAbove())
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
        buff.value      = mTable.getAdditional3BoostValue();
        buff.duration   = -1;
        buff.stack      = 0;
        buff.durationType = DURATION_TYPE_FOREVER;
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);

    printf("[昇格６適用後%s 会心率] : %.2f\n", status.name.c_str(), status.critRate);
    return ;
}


bool Himeko::isHpAbove() const 
{
    if(status.MaxHp <= 0) return false;
    float hpRate = (float)status.CurrentHp / (float)status.MaxHp;
    return hpRate >= mTable.getAdditional3HpAboveRate();
}

void Himeko::triggerFollowUp(Enemy& target, int select)
{
    std::vector<Character*>& party = g_ctx->getParty();
    float dmg_total = 0.0f;
    float dmg_personal = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.insert(targetEnemies.begin(), &target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstInspectEnemylightcone(&target, id);
    lightcone->onFirstFollowUpAttacklightcone(targetEnemies, select, id);
    //キャラの処理
    onFirstFollowUpAttackCharacter(targetEnemies, select);
    applyAdditional3Boost();
    //EPの追加
    gainEP(mTable.getFollowUpEP());

    printf("[%s] 追撃発動！\n", status.name.c_str());
    for(auto& enemy : targetEnemies)
    {
        dmg_personal = 0.0f;
        lightcone->onFirstInspectEnemylightcone(enemy, id);
        if(!target.isTargetable())
        {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "followup_total");
        }
        else
        {
            for(int i = 0; i < mTable.getFollowHitCount(); i++)
            {
                // 乱数生成の初期化
                isCrit = isCritical();
                //ダメージ計算
                dmg = mDamageCalc.Damage(this, &target, FollowUp, i, isCrit, 0.0f, 0.0f);
                dmg_total += dmg;

                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "follow-up" );
                lightcone->onCriticalHitlightcone(&target, isCrit, id);
            }

            //靭性削り
            reductionToughness(target, mTable.getFollowUpReduction(), ELEMENT_FIRE);

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
            //ダメージを与える
            target.takeDamage(static_cast<int>(dmg_total), this, "followup_total");
        }
        lightcone->onLastInspectEnemylightcone(enemy, id);
    }
    //遺物の処理
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(&target, id);
    lightcone->onLastFollowUpAttacklightcone(targetEnemies, select, id);
    //キャラの処理
    onLastFollowUpAttackCharacter(targetEnemies, select);
    applyAdditional3Boost();
    HimekoAdditional1(target);
    checkTargetableForEnemies(targetEnemies);
    //フラグをリセット
    canFollowUp = false;

    resetEnemyFirstToughness();

}

Himeko::~Himeko()
{
    //何もしない
}


//---------------------------------------------------------
//通常攻撃、スキル、ウルト、天賦詳細
//---------------------------------------------------------

void Himeko::useBasicAttack(Enemy& target, int select)
{
    printf("[%s] 通常攻撃\n", status.name.c_str());
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstInspectEnemylightcone(&target, id);
    lightcone->onFirstBasiclightcone(targetEnemies, select, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, select);
    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    //EPの追加
    gainEP(mTable.getBasicAttackEP());

    //敵が攻撃可能でないとき
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total");
    }
    else
    {
        for(int i = 0; i < mTable.getBasicAttackHitCount(); i++)
        {
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f);
            dmg_total += dmg;

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "basic" );
            lightcone->onCriticalHitlightcone(&target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_FIRE);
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
    onLastBasicCharacter(targetEnemies, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies);
    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, select);
    }

}

void Himeko::useSkill(Enemy& target, int select)
{
    printf("[%s] スキル:灼熱の波動\n", status.name.c_str());
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    std::vector<Enemy*>& targets = g_ctx->getAdjacentTargets(&target, select);
    BattleSimulator& sim = g_ctx->getBattleSimulator();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);
    for(Enemy* e : targets)
    {
        targetEnemies.push_back(e);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkilllightcone(targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(&target, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, select);
    applyAdditional3Boost();

    //EPの追加
    gainEP(mTable.getSkillEP());

    if(!target.isTargetable())
    {
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total");
    }
    else
    {

        for(int i = 0; i < mTable.getSkillHitCount_Main(); i++)
        { 
            // 乱数生成の初期化
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Skill, i, isCrit, 0.0f, 0.0f);
            //ダメージを合計
            dmg_total += dmg;   

            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            lightcone->onCriticalHitlightcone(&target, isCrit, id);
        }

        //靭性削り
        reductionToughness(target, mTable.getSkillReduction_Main(), ELEMENT_FIRE);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "skill_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "skill_total");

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
    lightcone->onLastInspectEnemylightcone(&target, id);
    resetEnemyFirstToughness();

    //隣接する敵
    for(auto t : targets)
    {
        lightcone->onFirstInspectEnemylightcone(t, id);
        float dmg_personal = 0.0f;

        if(!t->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total");
        }
        else
        {
            for(int i = 0; i < mTable.getSkillHitCount_Adj(); i++)
            {
                // 乱数生成の初期化
                isCrit = isCritical();

                //ダメージ計算
                dmg = mDamageCalc.Damage(this, t, Skill_Adjacent, i, isCrit, 0.0f, 0.0f);
                //ダメージを合計
                dmg_personal += dmg;
                //ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), isCrit, static_cast<int>(dmg), "CtoE", "skill" );

                lightcone->onCriticalHitlightcone(t, isCrit, id);
                
            }

            //靭性削り
            reductionToughness(*t, mTable.getSkillReduction_Adj(), ELEMENT_FIRE);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(t), false, static_cast<int>(dmg_personal), "CtoE", "skill_total" );
            //ダメージを与える
            t->takeDamage(static_cast<int>(dmg_personal), this, "skill_total");
        }

        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightcone->onLastInspectEnemylightcone(t, id);
        //キャラの処理
        HimekoAdditional1(*t);
    }

    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkilllightcone(targetEnemies, select, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, select);
    applyAdditional3Boost();
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies);
    resetEnemyFirstToughness();
    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, select);
    }

}

void Himeko::useSkillToCharacter(Character& target, int select)
{
    // 他のキャラクターにスキルを使用する場合の処理（ないので空でOK）  
}

void Himeko::useUltimate(Enemy& target, int select)
{
    printf("[%s] 奥義：終末の業火\n", status.name.c_str());
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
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
    lightcone->onFirstUltimatelightcone(targetEnemies, select, id);
    //キャラの処理
    onFirstUltimateCharacter(targetEnemies, select);
    applyAdditional3Boost();

    //EPの追加と消費
    consumeEP();
    gainEP(mTable.getUltEP());
   
    for(auto& e : enemies)
    {
        lightcone->onFirstInspectEnemylightcone(e, id);
        float dmg_personal = 0.0f;
        //敵が攻撃可能でないとき
        if(!e->isTargetable())
        {
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "ult_total");
        }
        else
        {
            // 乱数生成の初期化
            isCrit = isCritical();

            //ダメージ計算
            dmg = mDamageCalc.Damage(this, e, Ultimate, -1, isCrit, 0.0f, 0.0f);
            //ダメージを合計
            dmg_personal += dmg;

            //靭性削り
            reductionToughness(*e, mTable.getUltReduction(), ELEMENT_FIRE);
            //ログに記録
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg_personal), "CtoE", "ultimate_total" );
            lightcone->onCriticalHitlightcone(e, isCrit, id);
            //ダメージを与える
            e->takeDamage(static_cast<int>(dmg_personal), this, "ult_total");
        }
        dmg_total += dmg_personal;
        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightcone->onLastInspectEnemylightcone(e, id);
        //キャラの処理
        HimekoAdditional1(*e);
    }


    
    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimatelightcone(targetEnemies, select, id);
    //キャラの処理
    onLastUltimateCharacter(targetEnemies, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies);
    //奥義でも炎核スタックを積む
    trailblazingCharges++;
    if(trailblazingCharges >= 3)
    {
        canFollowUp = true;
        trailblazingCharges = 0;
    }
    applyAdditional3Boost();

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness();

    //[特別処理](攻撃の処理がすべて終了したとき)追撃が発動できるなら発動
    if(canFollowUp)
    {
        triggerFollowUp(target, select);
    }

}

void Himeko::useUltimateToCharacter(Character& target, int select)
{
    // 他のキャラクターに必殺技を使用する場合の処理（ないので空でOK）  
}

void Himeko::onBattleStart()
{
    mTable.Inititalize(&status);
}
void Himeko::onAlive()
{

}
void Himeko::onDead()
{
    
}

void Himeko::onTurnStart() {
    // ターン開始時の処理（なければ空でOK）
}
void Himeko::onMyTurnStart() {
}
void Himeko::onMyTurnEnd(std::vector<Enemy*>& targets, int select) {
}
void Himeko::onTurnEnd(std::vector<Enemy*>& targets, int select) {
    // ターン終了時の処理（なければ空でOK）
}
void Himeko::onInspectEnemy(Enemy& target, Character& source, int select)
{
}

void Himeko::onOwnInspectEnemy(Enemy& target, int select)
{
    if(hasBurnOrHimekoDebuff(target))
    {
        status.skill_DMG_Boost += mTable.getAdditional2DmgBoost();
    }
}

void Himeko::onInspectEnemyEnd(Enemy& target, Character& source, int select)
{
}

void Himeko::onOwnInspectEnemyEnd(Enemy& target, int select)
{
    if(hasBurnOrHimekoDebuff(target))
    {
        status.skill_DMG_Boost -= mTable.getAdditional2DmgBoost();
    }
}

void Himeko::onAttack(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnAttack(std::vector<Enemy*>& targets, int select)
{
    
}

void Himeko::onAttackEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
    
}

void Himeko::onOwnAttackEnd(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnBasicAttackStart(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onSkillStart(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnSkillStart(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onSkillEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnSkillEnd(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, int select)
{
}

void Himeko::onOwnSkillToCharacterStart(std::vector<Character*>& targets, int select)
{
}

void Himeko::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, int select)
{
}

void Himeko::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, int select)
{
}

void Himeko::onUltimateStart(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnUltimateStart(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnUltimateEnd(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, int select)
{
}

void Himeko::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, int select)
{
}

void Himeko::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, int select)
{
}

void Himeko::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, int select)
{
}

void Himeko::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnFollowUpAttack(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, int select)
{
}

void Himeko::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, int select)
{
}

void Himeko::onCriticalHit(Enemy& target, Character& source)
{
}

void Himeko::onOwnCriticalHit(Enemy& target)
{
}

void Himeko::onHealStart(std::vector<Character*>& targets, Character& source, int select)
{
}

void Himeko::onHealEnd(std::vector<Character*>& targets, Character& source, int select)
{
}

void Himeko::onHealedStart(Character& source, std::vector<Character*>& targets, int select)
{
}

void Himeko::onHealedEnd(Character& source, std::vector<Character*>& targets, int select)
{
}

void Himeko::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, int select)
{
}

void Himeko::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, int select)
{
}

void Himeko::onTakeDamaged(Enemy& target, int select) {
    // ダメージを受けた時の処理（なければ空でOK）
}

void Himeko::onEnemyKilled(Enemy& target, int select)
{
}
