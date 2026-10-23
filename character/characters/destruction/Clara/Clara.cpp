#include <cstdio>
#include <ctime>
#include <random>

#include "Clara.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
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
    mDamageCalc.SetTable(&mTable);
    loadPrameters();


    applyGiftDmgMigrationBuff(); //天賦のダメージ軽減を常時適用する
    applyAdditional3Buff(); //追加能力３を常時適用する

}

void Clara::loadPrameters()
{
    basicAttackEP = mTable.getBasicAttackEP();
    BasicAttackHitCount = mTable.getBasicAttackHitCount();
    basicAttackReduction = mTable.getBasicAttackReduction();
    skillEP = mTable.getSkillEP();
    skillHitCount = mTable.getSkillHitCount();
    skillReduction = mTable.getSkillReduction();
    ultDmgMitigrationBuffDuration = mTable.getUltDmgMitigrationBuffDuration();
    ultAggroUpBuffValue = mTable.getUltAggroUpBuffValue();
    ultAggroUpBuffDuration = mTable.getUltAggroUpBuffDuration();
    ultCounterAttackStackBuffDuration = mTable.getUltCounterAttackStackBuffDuration();
    ultCounterAttackStackBuffStack = mTable.getUltCounterAttackStackBuffStack();
    ultEP = mTable.getUltEP();
    giftDmgMitigrationBuffValue = mTable.getGiftDmgMitigrationBuffValue();
    followUpEP = mTable.getFollowUpEP();
    enhancedFollowUpEP = mTable.getEnhancedFollowUpEP();
    followUpReduction = mTable.getFollowUpReduction();
    enhancedFollowUpReduction = mTable.getEnhancedFollowUpReduction();
    additional1BaseRate = mTable.getAdditional1BaseRate();
    additional2Res = mTable.getAdditional2Res();
    additional3BuffValue = mTable.getAdditional3BuffValue();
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
    buff.duration = ultDmgMitigrationBuffDuration; 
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
    buff.value = ultAggroUpBuffValue; 
    buff.duration = ultAggroUpBuffDuration; 
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] アグロ上昇バフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_AGGRO_UP_ULT);
    addBuff(buff);
}

void Clara::applyGiftDmgMigrationBuff() 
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
    buff.value = giftDmgMitigrationBuffValue; 
    buff.duration = -1; // 永続
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_FOREVER; // 永続
    printf("[%s] ダメージ移行バフが適用されました。[%.2f]\n", status.name.c_str(), buff.value);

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
    buff.duration = ultCounterAttackStackBuffDuration; 
    buff.stack = ultCounterAttackStackBuffStack; 
    buff.durationType = DURATION_TYPE_TURN; 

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
    buff.value = additional3BuffValue; 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; // 永続
    printf("[%s] 追加3バフが適用されました。\n", status.name.c_str());

    removeBuffByBuffId(BUFFID_CLARA_ADDITIONAL3);
    addBuff(buff);
}


void Clara::useCounterAttack(Enemy& target, BattleContext& ctx, int select)
{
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
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    lightcone->onFirstFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    // キャラの処理
    onFirstFollowUpAttackCharacter(targetEnemies, ctx, select);
    // EPの追加
    gainEP(followUpEP);

    
    // 敵が攻撃可能でないとき
    if(!e->isTargetable())
    {   
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
    }
    // 敵が攻撃可能なとき
    else
    {
        isCrit = isCritical();
        //ダメージ計算
        dmg = mDamageCalc.Damage(this, e, FollowUp, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;

        //靭性削り
        reductionToughness(*e, followUpReduction, ELEMENT_PHYSICAL, ctx);

        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );

        lightcone->onCriticalHitlightcone(ctx, e, isCrit, id);
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
       
    }
    
    // 遺物の処理
    // 光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, e, id);
    lightcone->onLastFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    // キャラの処理
    onLastFollowUpAttackCharacter(targetEnemies, ctx, select);
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    // 弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}
        
        


void Clara::useCounterAttackByStack(Enemy& target, BattleContext& ctx, BuffEntry& buff, int select)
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
    lightcone->onFirstInspectEnemylightcone(ctx, e, id);
    lightcone->onFirstFollowUpAttacklightcone(ctx, targetEnemies, ctx.getEnemyIndex(e), id);
    //キャラの処理
    onFirstFollowUpAttackCharacter(targetEnemies, ctx, select);

    if(buff.stack <= 0) // 反撃スタックが0の場合
    {
        printf("[%s] 反撃スタックが0のため、反撃を行えませんでした。\n", status.name.c_str());
        return ;
    }

    buff.stack -= 1; // スタックを1減らす

    // EPの追加
    gainEP(enhancedFollowUpEP);

    printf("[%s] 反撃（スタック）\n", status.name.c_str());

    // 敵が攻撃可能でないとき
    if(!e->isTargetable())
    {
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), false, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
    }
    // 敵が攻撃可能なとき
    else
    {  
           isCrit = isCritical();

        //ダメージ計算
        dmg = mDamageCalc.Damage(this, e, EnhancedFollowUp, -1, isCrit, 0.0f, 0.0f, ctx);

        dmg_total += dmg;

        //靭性削り
        reductionToughness(*e, enhancedFollowUpReduction, ELEMENT_PHYSICAL, ctx);
        
        // ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg_total), "CtoE", "follow-up_total" );
        lightcone->onCriticalHitlightcone(ctx, e, isCrit, id);
        //ダメージを与える
        e->takeDamage(static_cast<int>(dmg_total), this, "counter", ctx);
        

        //敵１体に対する処理
        //遺物の処理
        //光円錐の処理
        lightcone->onLastInspectEnemylightcone(ctx, e, id);
        //キャラの処理
        

        //隣接する敵へのダメージ処理
        for(auto adjacentEnemy : adjacentEnemies)
        {   
            lightcone->onFirstInspectEnemylightcone(ctx, adjacentEnemy, id);
            
            float dmg_personal = 0.0f;
            isCritOnAttack = false;
            // 敵が攻撃可能でないとき
            if(!adjacentEnemy->isTargetable())
            {
                // ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(adjacentEnemy), false, static_cast<int>(dmg_personal), "CtoE", "follow-up_total" );
                //ダメージを与える
                adjacentEnemy->takeDamage(static_cast<int>(dmg_personal), this, "counter", ctx);
            }
            else
            {
                isCrit = isCritical();
                dmg_personal = mDamageCalc.Damage(this, adjacentEnemy, EnhancedFollowUp_Adjacent,
                -1, isCrit, 0.0f, 0.0f, ctx);
                dmg_total += dmg_personal;

                reductionToughness(*adjacentEnemy, enhancedFollowUpReduction, ELEMENT_PHYSICAL, ctx);
                // ログに記録
                BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(adjacentEnemy), isCrit, static_cast<int>(dmg_personal), "CtoE", "follow-up_total" );
            }
            //ダメージを与える
            adjacentEnemy->takeDamage(static_cast<int>(dmg_personal), this, "counter", ctx);

            //敵１体に対する処理
            //遺物の処理
            //光円錐の処理
            lightcone->onLastInspectEnemylightcone(ctx, adjacentEnemy, id);
            //キャラの処理
        }
    }
    //すべての隣接する敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightcone->onLastFollowUpAttacklightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

Clara::~Clara()
{
    //何もしない
}


void Clara::useBasicAttack(Enemy& target, BattleContext& ctx, int select) 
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
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
    //EPの追加
    gainEP(basicAttackEP);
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
        isCrit = isCritical();

        //ダメージ計算
        dmg = mDamageCalc.Damage(this, &target, Basic, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;

        //靭性削り
        reductionToughness(target, basicAttackReduction, ELEMENT_PHYSICAL, ctx);
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理
       
    //光円錐の処理
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    lightcone->onLastBasiclightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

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
    lightcone->onFirstSkilllightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onFirstSkillCharacter(targetEnemies, ctx, select);
    //EPの追加
    gainEP(skillEP);
    //スキルの処理
    
    printf("[%s] スキル\n", status.name.c_str());

    for(auto e : enemies)
    {
        lightcone->onFirstInspectEnemylightcone(ctx, e, id);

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
            dmg = mDamageCalc.Damage(this, e, Skill, -1, isCrit, 0.0f, 0.0f, ctx);
            dmg_personal += dmg;
            BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg), "CtoE", "skill" );
            
            //MARKが付与されている場合、追加でダメージを与える
            if(BuffEntry* buff = searchBuff(DEBUFFID_CLARA_COUNTER_MARK, e); buff != nullptr)
            {  
                //SkillHitCount回攻撃する  
                for(int i = 0; i < skillHitCount; i++)
                {
                    isCrit = isCritical();

                    //ダメージ計算
                    dmg = mDamageCalc.Damage(this, e, EnhancedSkill, i, isCrit, 0.0f, 0.0f, ctx);
                    dmg_personal += dmg;
                    //ログに記録
                    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(e), isCrit, static_cast<int>(dmg), "CtoE", "skill" );

                    lightcone->onCriticalHitlightcone(ctx, e, isCrit, id);
                }    
                //MARKを削除する
                if(buff->buffId == DEBUFFID_CLARA_COUNTER_MARK)
                {
                    e->removeBuffByBuffId(DEBUFFID_CLARA_COUNTER_MARK);
                }
            }
                
            //靭性削り
            reductionToughness(*e, skillReduction, ELEMENT_PHYSICAL, ctx);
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
        lightcone->onLastInspectEnemylightcone(ctx, e, id);
        //キャラの処理

    }
    //すべての敵の攻撃が終了した
    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkilllightcone(ctx, targetEnemies, select, id);
    //キャラの処理
    onLastSkillCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);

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
    lightcone->onFirstUltimateBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onFirstUltimateBuffCharacter(targetCharacters, ctx, select);

    //EPの消費と追加
    consumeEP();
    gainEP(5.0f);

    //ウルトの処理
    applyUltDmgMigrationBuff();         //ダメージ軽減バフ
    applyUltAggroUpBuff();              //ヘイト値上昇バフ
    applyCounterAttackStackBuff();      //反撃スタックバフ

    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimateBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onLastUltimateBuffCharacter(targetCharacters, ctx, select);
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
    


void Clara::onInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Clara::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Clara::onInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Clara::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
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

void Clara::onHealStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onHealEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Clara::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
    // 反撃スタックがある場合
    if(hasBuffStack(BUFFID_CLARA_COUNTER_STACK))
    {
        //スタックによる反撃を行う
        BuffEntry* buff = getBuff(BUFFID_CLARA_COUNTER_STACK);
        useCounterAttackByStack(target, ctx, *buff, select);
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

void Clara::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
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
